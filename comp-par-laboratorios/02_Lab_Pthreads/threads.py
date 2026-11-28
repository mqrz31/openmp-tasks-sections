"""Duas threads com contagem CPU-bound (GIL tradicional CPython)."""
import sys
import time
import threading


def contagem_pesada(n):
    while n > 0:
        n -= 1

if __name__ == "__main__":
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 100_000_000
    inicio = time.perf_counter()
    t1 = threading.Thread(target=contagem_pesada, args=(n,))
    t2 = threading.Thread(target=contagem_pesada, args=(n,))
    t1.start()
    t2.start()
    t1.join()
    t2.join()
    print(f"[Python Threads] N={n} (2 vezes) | Tempo: {time.perf_counter() - inicio:.6f} segundos")
