#!/usr/bin/env python3
"""pack_update.py: wrap the patched files as an update title for Wii Party U (install with WUP Installer GX2).
The installed game is not touched; deleting the update in System Settings > Data Management brings the original back.
The package holds game code from your own dump: keep it private.
With --unpack the unpacked update is also put there (for Cemu: mlc01/usr/title/0005000e/10137e00)."""
import argparse,hashlib,re,shutil,subprocess,sys,tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).parent)); import wupfst
VERSION=0x161      # raise it for every new package: the part numbers come from it (docs/DEVELOPMENT.md)
ROOT=Path(__file__).resolve().parents[1]; ap=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--game',type=Path,required=True,help='dump of the European game: folder with code, content and meta'); ap.add_argument('--otp',type=Path,required=True,help='otp.bin of your console'); ap.add_argument('--nuspacker',type=Path,required=True,help='NUSPacker.jar')
ap.add_argument('--out',type=Path,default=ROOT/'dist/WiiPartyU8'); ap.add_argument('--unpack',type=Path,help='also put the unpacked update here')
arg=ap.parse_args(); GAME,JAR=arg.game.resolve(),arg.nuspacker.resolve()
key=arg.otp.read_bytes()[0xE0:0xF0]; assert hashlib.sha1(key).hexdigest()=='6a0b87fc98b306ae3366f0e0a88d0b06a2813313','this is not the otp.bin of a Wii U'; key=key.hex()
def sub(p,pairs):
    s=p.read_text(encoding='utf-8-sig')
    for a,b in pairs:
        s,n=re.subn(a,b,s); assert n==1,(p.name,a,n)
    p.write_text(s,encoding='utf-8')
build,out=ROOT/'build/code',arg.out.resolve()
if out.exists(): sys.exit(f'{out} exists already, move it away first')
out.parent.mkdir(parents=True,exist_ok=True)
with tempfile.TemporaryDirectory(prefix='upd-',dir=out.parent) as w:
    w=Path(w); r=w/'title'; shutil.copytree(GAME/'code',r/'code',ignore=shutil.ignore_patterns('title.*')); shutil.copytree(GAME/'meta',r/'meta'); (r/'content').mkdir(); (w/'packed').mkdir()
    own=ROOT/'build/content'; shutil.copytree(own,r/'content',dirs_exist_ok=True)      # new files: shirts 5-8
    (r/'content/w8.txt').write_text('Wii Party U, eight players\n')
    n=0
    for f in build.glob('*.rp[xl]'): assert (r/'code'/f.name).exists(); shutil.copyfile(f,r/'code'/f.name); n+=1
    assert n==7,n      # main program, menu, five boards
    sub(r/'code/app.xml',[('0005000010137E00','0005000E10137E00'),(r'(<title_version[^>]*>)[0-9A-Fa-f]+',r'\g<1>%04X'%VERSION),(r'(<app_type[^>]*>)80000000',r'\g<1>0800001B')])
    # meta.xml keeps the ID of the GAME (as in official updates), otherwise the console refuses the save data: 160-0101
    sub(r/'meta/meta.xml',[(r'(<title_version[^>]*>)\d+',r'\g<1>%d'%VERSION)])
    if arg.unpack: shutil.copytree(r,arg.unpack)
    (w/'encryptKeyWith').write_text(key+'\n')
    p=subprocess.run(['java','-jar',str(JAR),'-in',str(r),'-out',str(w/'packed')],cwd=w,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
    if p.returncode or 'Exception' in p.stdout or not (w/'packed/title.tik').is_file(): sys.exit(p.stdout.replace(key,'<key>').replace(key.upper(),'<key>')[-2500:])
    # NUSPacker lists only the files of the update; add links to all other files of the game (see wupfst.py)
    k=w/'packed'; tm=wupfst.Tmd((k/'title.tmd').read_bytes()); tk=wupfst.title_key((k/'title.tik').read_bytes(),bytes.fromhex(key)); f0=k/'00000000.app'
    heads,root=wupfst.parse(wupfst.aes(tk,bytes(16),f0.read_bytes())); base=wupfst.parse((GAME/'code/title.fst').read_bytes())[1]
    wupfst.add_links(root.kid('content'),base.kid('content')); wupfst.sort_tree(root); fst=wupfst.build(heads,root); f0.write_bytes(wupfst.aes(tk,bytes(16),fst,True)); tm.set0(fst); wupfst.renumber(k,tm,VERSION); (k/'title.tmd').write_bytes(tm.d)
    (w/'packed').rename(out)
t=(out/'title.tmd').read_bytes(); print('title %s version %d type %s contents %d size %.1f MB'%(t[0x18c:0x194].hex(),int.from_bytes(t[0x1dc:0x1de],'big'),t[0x194:0x198].hex(),int.from_bytes(t[0x1de:0x1e0],'big'),sum(f.stat().st_size for f in out.iterdir())/1e6))
r=subprocess.run([sys.executable,str(Path(__file__).with_name('pkgcheck.py')),str(out),str(GAME)],input=key,text=True); sys.exit(r.returncode)
