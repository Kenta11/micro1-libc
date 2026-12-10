#!/usr/bin/env python3
import os
import shlex
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
M1CC = shlex.split(os.environ.get("M1CC", "m1cc"))
FLAGS = ["--sysroot=" + os.path.join(ROOT, "build"), "-I" + os.path.join(ROOT, "include")]
M1SIM = os.environ.get("M1SIM", "m1sim")
if "/" in M1SIM:
    M1SIM = os.path.abspath(M1SIM)
MICROONE = os.path.abspath(os.environ.get("MICROONE", "MICROONE.O"))


def run(source, workdir):
    r = subprocess.run([*M1CC, *FLAGS, "-o", os.path.join(workdir, "a.b"), source],
                       capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError("compile failed:\n" + r.stdout + r.stderr)
    command = "load\na.b\nload\n%s\nchange\npc\n200\n.\nrun\n101\n500000000\nend\n" % MICROONE
    log = subprocess.run([M1SIM], input=command, capture_output=True, text=True,
                         errors="replace", cwd=workdir, timeout=600).stdout
    with open(os.path.join(workdir, "MSIM.LPT"), errors="replace") as f:
        return f.read().replace("\r", ""), log


def main():
    names = sorted(n[:-2] for n in os.listdir(HERE) if n.endswith(".c"))
    failed = 0
    for name in names:
        with tempfile.TemporaryDirectory() as tmp:
            try:
                with open(os.path.join(HERE, name + ".out")) as f:
                    expected = f.read()
                out, log = run(os.path.join(HERE, name + ".c"), tmp)
                ok = out == expected and "CPU HALTED" in log and "OV LAMP" not in log
                detail = out[-400:]
            except Exception as e:
                ok, detail = False, str(e)
        failed += not ok
        print("%-10s %s" % (name, "ok" if ok else "FAILED\n" + detail))
    print("%d tests, %d failed" % (len(names), failed))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
