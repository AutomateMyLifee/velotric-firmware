import sys, glob, subprocess
print('default python:', sys.executable, sys.version)
# find an interpreter with capstone
candidates = [sys.executable, '/usr/bin/python3']
candidates += glob.glob('/home/hermes/.hermes/tools/python-*/bin/python3')
candidates += glob.glob('/home/hermes/.hermes/installs/*/env/bin/python*')
for c in candidates:
    try:
        r = subprocess.run([c, '-m', 'pip', 'show', 'capstone'], capture_output=True, text=True, timeout=30)
        if r.returncode == 0:
            print('CAPSTONE OK:', c)
    except Exception as e:
        print(c, 'err', e)
