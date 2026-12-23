# The Xcode project points at files on Jiwoo's Mac. Recreate them from the copies embedded in BinaryData.cpp.
import re,os
s=open('JuceLibraryCode/BinaryData.cpp').read()
h=os.path.expanduser('~')
for sym,paths in {'Talina_DEMO_otf':['Library/Fonts/Talina DEMO.otf','Downloads/talina-demo/Talina DEMO.otf'],'matcha_cup_png':['Downloads/matcha_cup.png']}.items():
    names=dict(re.findall(r'const char\* (\w+) = \(const char\*\) (\w+);',s)); arr=names[sym]
    b=re.search(r'const unsigned char '+arr+r'\[\] =\s*\{(.*?)\};',s,re.S)
    if b: data=bytes(int(x) for x in b.group(1).split(',') if x.strip())
    else: raise SystemExit('unexpected BinaryData format for '+sym)
    if data[-2:]==b'\0\0': data=data[:-2]
    for p in paths:
        p=os.path.join(h,p); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'wb').write(data); print(p,len(data),data[:4])
