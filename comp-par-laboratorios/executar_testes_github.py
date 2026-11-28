#!/usr/bin/env python3
"""Executa os programas no runner GitHub Actions e guarda saídas reais.
Não transforma valores simulados em medições e não altera dados dos programas.
"""
from pathlib import Path
import os, re, subprocess, sys, csv, time, shutil
R=Path(__file__).resolve().parent
LOG=R/'logs_github'; IM=R/'prints_github'; LOG.mkdir(exist_ok=True);IM.mkdir(exist_ok=True)
rows=[]

def run(chave, cmd, categoria, threads=1, repeticao=1, entrada=None, timeout=110):
    print('EXECUTANDO',chave,flush=True)
    try:
        started=time.perf_counter()
        p=subprocess.run(cmd,input=entrada,text=True,capture_output=True,timeout=timeout,cwd=R,env={**os.environ,'OMP_NUM_THREADS':str(threads)})
        elapsed=time.perf_counter()-started
        output=f'$ {" ".join(map(str,cmd))}'+(f' < {entrada.strip()}' if entrada else '')+'\n'+p.stdout+p.stderr+f'\n[GitHub Actions] tempo total: {elapsed:.6f} s; exit_code={p.returncode}\n'
        ok=p.returncode==0
        if categoria=='varredura':
            ok=ok and ('Pares=' in output)
        if categoria=='matmul':
            ok=ok and ('Validacao=CORRETO' in output)
        if categoria=='menu':
            ok=ok and ('CORRETO' in output if 'soma_vetores' in chave else True)
    except subprocess.TimeoutExpired:
        elapsed=timeout; output=f'$ {" ".join(cmd)}\nTimeout apos {timeout}s\n';ok=False
    (LOG/(chave+'.txt')).write_text(output)
    rows.append(dict(exercicio=chave,categoria=categoria,threads=threads,repeticao=repeticao,tempo_total_s=f'{elapsed:.7f}',sucesso=ok))
    if not ok:print('FALHA',chave,flush=True)
    else:print('CORRETO',chave,flush=True)
    return output

def imprime(chave,cmd,categoria,**kw):
    o=run(chave,cmd,categoria,**kw)
    if 'CORRETO' not in o and 'Saldo' not in o and categoria!='pipes' and categoria!='varredura' and categoria!='matmul' and categoria!='python':
        print(o[-400:])

def ambiente():
    parts=[]
    for cmd in (['uname','-a'],['gcc','--version'],['python3','--version'],['lscpu'],['free','-h']):
        p=subprocess.run(cmd,capture_output=True,text=True)
        parts.append('$ '+' '.join(cmd)+'\n'+p.stdout)
    (LOG/'ambiente.txt').write_text('\n'.join(parts))
    for d in ('01_Pipes_e_Memoria','02_Lab_Pthreads','03_Lab_Hierarquia_Cache'):
        cmd=['make','-C',d,'clean','all']
        p=subprocess.run(cmd,cwd=R,text=True,capture_output=True)
        (LOG/(d+'_compilacao.txt')).write_text('$ '+' '.join(cmd)+'\n'+p.stdout+p.stderr)
        if p.returncode:raise RuntimeError('Falha na compilacao '+d+'\n'+p.stderr)


def imagem(chave,rotulo,logs):
    from PIL import Image, ImageDraw, ImageFont
    blocks=[]
    for name in logs:
        content=(LOG/name).read_text(errors='replace').splitlines()
        blocks.append('-------------------- '+name+' --------------------')
        blocks.extend(line[:150] for line in content[-22:])
        blocks.append('')
    # Separar em capturas com no maximo 54 linhas para garantir legibilidade
    fontfile='/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf'
    font=ImageFont.truetype(fontfile,19)
    for idx in range(0,len(blocks),54):
        segment=blocks[idx:idx+54]
        width=1500;height=100+len(segment)*28
        im=Image.new('RGB',(width,height),'#111821');draw=ImageDraw.Draw(im)
        draw.text((24,12),rotulo,fill='#e5eaf0',font=font)
        for i,line in enumerate(segment):
            draw.text((24,64+i*28),line,fill='#d3e5e9',font=font)
        fname=f'{chave}_{idx//54+1}.png'
        im.save(IM/fname)

def main():
    ambiente()
    a=R/'01_Pipes_e_Memoria';b=R/'02_Lab_Pthreads';c=R/'03_Lab_Hierarquia_Cache'
    for exe in ('pipes_palindromo','memoria_palindromo','memoria_inverter'):
        for palavra in ('arara','casa'):
            imprime(f'{exe}_{palavra}',[str(a/exe)],'pipes',entrada=palavra+'\n')
    for rep in range(1,6):
        imprime(f'contacorrente_f1_r{rep}',[str(b/'contacorrente_f1')],'conta',repeticao=rep)
    for exe in ('contacorrente_seq','contacorrente_f2'):
        for rep in range(1,4):
            imprime(f'{exe}_r{rep}',[str(b/exe)],'conta',threads=2 if exe.endswith('f2') else 1,repeticao=rep)
    for exe,param in (('primos',1200000),('monte_carlo_pi',5000000),('soma_vetores',10000000)):
        for t in (1,2,4,8):
            for rep in range(1,4):
                imprime(f'{exe}_t{t}_r{rep}',[str(b/exe),str(param),str(t)],'menu',threads=t,repeticao=rep)
    for exe in ('seq.py','threads.py'):
        for rep in range(1,4):
            imprime(f'{exe[:-3]}_r{rep}',[sys.executable,str(b/exe),'5000000'],'python',repeticao=rep)
    for n in (512,1024,2048,4096,8192):
        for modo in ('linha','coluna'):
            imprime(f'varredura_{modo}_{n}',[str(c/f'varredura_{modo}_O3'),str(n)],'varredura')
    for modo in ('padrao','bloco'):
        for opt in ('O0','O3'):
            for n in (512,1024):
                imprime(f'matmul_{modo}_{opt}_{n}',[str(c/f'matmul_{modo}_{opt}'),str(n)]+(['64'] if modo=='bloco' else []),'matmul',timeout=100)
    for modo in ('padrao','bloco'):
        for t in (1,2,4,8,16):
            for rep in range(1,4):
                imprime(f'pthread_{modo}_t{t}_r{rep}',[str(c/f'matmul_pthreads{"_bloco" if modo=="bloco" else ""}_O3'),'512',str(t)]+(['64'] if modo=='bloco' else []),'matmul',threads=t,repeticao=rep)
    with (R/'dados_github.csv').open('w',newline='') as fp:
        wr=csv.DictWriter(fp,rows[0].keys());wr.writeheader();wr.writerows(rows)
    imgs={
      'pipes':['pipes_palindromo_arara.txt','pipes_palindromo_casa.txt'],
      'memoria_palindromo':['memoria_palindromo_arara.txt','memoria_palindromo_casa.txt'],
      'memoria_inverter':['memoria_inverter_arara.txt','memoria_inverter_casa.txt'],
      'conta':['contacorrente_seq_r1.txt','contacorrente_f1_r1.txt','contacorrente_f1_r5.txt','contacorrente_f2_r1.txt'],
      'primos':['primos_t1_r1.txt','primos_t2_r1.txt','primos_t4_r1.txt','primos_t8_r1.txt'],
      'monte_carlo_pi':['monte_carlo_pi_t1_r1.txt','monte_carlo_pi_t2_r1.txt','monte_carlo_pi_t4_r1.txt','monte_carlo_pi_t8_r1.txt'],
      'soma_vetores':['soma_vetores_t1_r1.txt','soma_vetores_t2_r1.txt','soma_vetores_t4_r1.txt','soma_vetores_t8_r1.txt'],
      'python_gil':['seq_r1.txt','threads_r1.txt'],
      'varredura':['varredura_linha_8192.txt','varredura_coluna_8192.txt'],
      'matmul':['matmul_padrao_O3_512.txt','matmul_bloco_O3_512.txt'],
      'pthreads':['pthread_padrao_t1_r1.txt','pthread_padrao_t4_r1.txt','pthread_padrao_t8_r1.txt'],
      'pthreads_bloco':['pthread_bloco_t1_r1.txt','pthread_bloco_t4_r1.txt','pthread_bloco_t8_r1.txt'],
    }
    for k,logs in imgs.items():imagem(k,'Resultados dos programas - GitHub Actions (execucao real)',logs)
    print('TESTES FINALIZADOS',len(rows),'execucoes;',sum(x['sucesso'] for x in rows),'sucessos',flush=True)
if __name__=='__main__':main()