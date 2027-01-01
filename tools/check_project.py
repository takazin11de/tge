"""Check repository links and packaged editor files without a compiler."""
from pathlib import Path
import json
import re
import zipfile
from xml.etree import ElementTree

root = Path(__file__).resolve().parents[1]
errors = []

def check(base, target, source):
    path = (base / target).resolve()
    if root not in (path, *path.parents) or not path.exists():
        errors.append(f'{source}: {target}')

for doc in root.rglob('*.md'):
    if set(doc.relative_to(root).parts) & {'build', 'dist', '.git', 'out'}:
        continue
    for target in re.findall(r'\]\(([^)\s]+)\)', doc.read_text(encoding='utf-8')):
        if not target.startswith(('https:', 'http:', 'mailto:', '#')):
            check(doc.parent, target.split('#')[0], doc.relative_to(root))

for name in ('Makefile', 'tests/test.cmd', 'tests/verify.cmd'):
    text = (root / name).read_text(encoding='utf-8').replace('\\', '/')
    for target in re.findall(r'\b(?:tests|tools|examples|runtime|src)/[\w./-]+\.(?:py|cmd|c|h|rc)\b', text):
        check(root, target, name)

with zipfile.ZipFile(root / 'tge-c.vsix') as archive:
    if archive.testzip():
        errors.append('Invalid VSIX checksum')
    for name in ('README.md', 'package.json', 'extension.js'):
        raw = archive.read('extension/' + name)
        local = (root / 'editors/vscode' / name).read_bytes()
        if raw.replace(b'\r\n', b'\n') != local.replace(b'\r\n', b'\n'):
            errors.append(f'Outdated VSIX: {name}')
    manifest = ElementTree.fromstring(archive.read('extension.vsixmanifest'))
    version = json.loads(archive.read('extension/package.json'))['version']
    if json.loads(archive.read('extension/package.json')).get('license') != '0BSD':
        errors.append('VSIX license identifier mismatch')
    if manifest.findtext('.//{*}License') != 'extension/LICENSE.txt':
        errors.append('VSIX license path mismatch')
    if archive.read('extension/LICENSE.txt').splitlines() != (root / 'LICENSE').read_bytes().splitlines():
        errors.append('VSIX license text mismatch')
    if manifest.find('.//{*}Identity').get('Version') != version:
        errors.append('VSIX version mismatch')

if errors:
    raise SystemExit('\n'.join(errors))
print('Documentation links, test paths and VSIX OK')
