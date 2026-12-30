"""Clean build of NTHORDER.DLL (Order & Chaos, DOS), then the comparison.

    python3 build.py            # exit 0 only if the DLL built is byte-identical to the original

Deletes obj/, ref/ and out/, stages everything again (prepare.py), then in headless DOSBox Staging: BBSMSX, BCC, TLINK.
TLINK's output is the DLL; nothing is changed after the link and nothing is taken from the original DLL.
"""
import shutil, subprocess, sys
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import dos, prepare

TOOLS = {'BC31/BIN/BCC.EXE': '87c6dfbad817', 'BC31/BIN/TLINK.EXE': 'ab8b8b96c1bd', 'BBSV6/BBSMSX.EXE': 'dec916da1c16',
         'RUN286/BC3/LIB/C0PHDLL.OBJ': '6a22aed8ab93', 'RUN286/BC3/LIB/PHAPI.LIB': '9a3858381611',
         'BBSV6/DLIB/GALIMP.LIB': 'f2dbdf67b221', 'BBSV6/DLIB/GSBLIMP.LIB': 'b2d1d7eba42b'}
# The release was linked without a floating-point library: TLINK reports these two symbols, counts them as 0 (plain
# 80x87 instructions) and writes the DLL all the same.  Any other link message is a failure.
EXPECTED = {f'Error: Undefined symbol {s} in module OCWORLD.C' for s in ('FIWRQQ', 'FIDRQQ')}


def build():
    for d in (prepare.OBJ, prepare.REF, prepare.OUT): shutil.rmtree(d, ignore_errors=True)
    prepare.main()
    bad = dos.run(prepare.OBJ, 'RUN.BAT', 1800) != 0
    for d in prepare.OBJ.glob('xdg-*'): shutil.rmtree(d)
    for o in prepare.OBJECTS:
        log = prepare.OBJ / f'{o}.LOG'
        errors = [l for l in log.read_text('latin1').splitlines() if l.startswith(('Error', 'Fatal'))] if log.exists() else ['not run']
        if errors or not (prepare.OBJ / f'{o}.OBJ').exists(): bad = True; print(f'{o}: failed', *errors, sep='\n    ')
    log = prepare.OBJ / 'LINK.LOG'
    said = {l.strip() for l in log.read_text('latin1').splitlines()[1:] if l.strip()} if log.exists() else {'TLINK did not run'}
    for l in sorted(said): print('TLINK:', l, '(expected)' if l in EXPECTED else '')
    if bad or said != EXPECTED or not (prepare.OBJ / prepare.DLL).exists(): print('build failed'); return 1
    prepare.OUT.mkdir()
    shutil.copyfile(prepare.OBJ / prepare.DLL, prepare.OUT / prepare.DLL)
    return 0


if __name__ == '__main__':
    for tool, sha in TOOLS.items():
        assert sha256((dos.KIT / tool).read_bytes()).hexdigest().startswith(sha), f'{tool} is not the expected file'
    failed = build()
    sys.exit(1 if failed else subprocess.run([sys.executable, '-B', str(prepare.HERE / 'compare.py')]).returncode)
