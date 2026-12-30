"""Stage the inputs of the NTHORDER.DLL (Order & Chaos 1.00.2, archive "6.25 DOS") build in obj/ and ref/.

Compiler options are those of the Major BBS 6.2 SDK's MAKDLL.CFG, link options those of its link step.  Every other
input is a genuine vendor file that DOS reads from the build kit (K:).  The release archive is only read.
"""
import io, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, OBJ, REF, OUT = (HERE / d for d in ('SRC', 'obj', 'ref', 'out'))
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Order&Chaos/'
               'Order&Chaos 6.25 DOS.zip')
INNER, DLL, MSGFILE = 'NTHORD.ZIP', 'NTHORDER.DLL', 'NTHORDER.MSG'
SHA = '94bd68d8bbdf44f0f21c5749564d229aba096eb44761d755c832ae38b19e619f'
OBJECTS = ('OCWORLD', 'OCNEWS', 'NTHORDER')         # link order
CFG = ['-2 -P-c -d -mh! -h -Tt', '-O -DTSC_C -DPHARLAP -K -c', '-O -Ob -Oe -Os -k- -Ol -Op',
       '-w- -g0 -j250', r'-I.;K:\BBSV6\SRC;K:\BC31\INCLUDE;K:\RUN286\INC']
START = r'K:\RUN286\BC3\LIB\C0PHDLL'
LIBS = [r'K:\RUN286\BC3\LIB\PHAPI', r'K:\BBSV6\DLIB\GALIMP', r'K:\BBSV6\DLIB\GSBLIMP']


def member(name):
    """One file of the inner NTHORD.ZIP, straight from the release archive (read only)."""
    with zipfile.ZipFile(ARCHIVE) as outer:
        with zipfile.ZipFile(io.BytesIO(outer.read(INNER))) as inner: return inner.read(name)


def put(name, lines): (OBJ / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def main():
    """Fill ref/ and obj/: the original, sources as DOS text (code page 437), the message file, batch files."""
    for d in (REF, OBJ): d.mkdir(exist_ok=True)
    original = member(DLL)
    assert sha256(original).hexdigest() == SHA, 'not the expected DLL'
    (REF / DLL).write_bytes(original)
    (OBJ / MSGFILE).write_bytes(member(MSGFILE))        # BBSMSX makes the message numbers, NTHORDER.H, of it
    for f in SRC.iterdir(): (OBJ / f.name).write_bytes(f.read_text('utf-8').replace('\n', '\r\n').encode('cp437'))
    put('CC.CFG', CFG)
    put('BUILD.LNK', [START + ' +'] + [o + ' +' for o in OBJECTS[:-1]] + [
        OBJECTS[-1], DLL, 'NTHORDER.MAP', ' '.join(LIBS) + ' /Twd /s /n', 'NTHORDER.DEF'])
    put('RUN.BAT', ['@echo off', r'path k:\bc31\bin', r'k:\bbsv6\bbsmsx NTHORDER > MSX.LOG'] +
        [f'bcc +CC.CFG {o}.C > {o}.LOG' for o in OBJECTS] + ['tlink @BUILD.LNK > LINK.LOG', 'exit'])


if __name__ == '__main__':
    main()
