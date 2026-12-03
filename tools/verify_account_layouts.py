"""Check selected-account layouts and pointer navigation in the shared LVGL UI."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse
import json
import subprocess
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--output', type=Path, default=ROOT / 'visuals/account-counts')
out = parser.parse_args().output
out.mkdir(parents=True, exist_ok=True)
with TemporaryDirectory(prefix='quotamon-accounts-') as temporary:
    frames = Path(temporary)
    result = subprocess.run([str(ROOT / 'build/native/espmonitor_sim.exe'), '--render-account-counts', str(frames)],
                            capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=ROOT)
    assert result.returncode == 0, result.stdout + result.stderr
    assert '[Warn]' not in result.stdout + result.stderr, result.stdout + result.stderr
    checks = json.loads((frames / 'checks.json').read_text(encoding='utf-8'))
    assert checks['passed'] and not checks['production_layout_changed']
    for name in [f'home-{count}' for count in range(6)] + ['home-6-last-page', 'home-20-last-page']:
        with Image.open(frames / (name + '.ppm')) as picture:
            assert picture.size == (800, 480)
            picture.save(out / (name + '.png'))
(out / 'checks.json').write_text(json.dumps(checks, indent=2) + '\n', encoding='utf-8')
print('Account layout checks passed for 0 to 5 selected accounts, non-contiguous selections, detail navigation and pagination with 6 or 20 accounts.')
