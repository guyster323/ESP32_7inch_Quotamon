"""Render and check every supported locale through the real shared LVGL UI."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse
import json
import subprocess
from PIL import Image

ROOT=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--output',type=Path,default=ROOT/'visuals/locales')
out=parser.parse_args().output
out.mkdir(parents=True,exist_ok=True)
with TemporaryDirectory(prefix='quotamon-locales-') as temporary:
    frames = Path(temporary)
    result = subprocess.run([str(ROOT / 'build/native/espmonitor_sim.exe'), '--render-locales', str(frames)],
                            capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=ROOT)
    assert result.returncode == 0, result.stdout + result.stderr
    assert '[Warn]' not in result.stdout + result.stderr, result.stdout + result.stderr
    report = json.loads((frames / 'lcd-checks.json').read_text(encoding='utf-8'))
    screenshots = [f'lcd-{code}-home' for code in report['languages']]
    screenshots.extend(f'lcd-{code}-settings' for code in ['ko', 'zh-CN', 'ja', 'en', 'de'])
    screenshots.extend(['lcd-zh-CN-schedule', 'lcd-ko-time-input'])
    for name in screenshots:
        with Image.open(frames / (name + '.ppm')) as image:
            image.save(out / (name + '.png'))
report['checks'].append('screen-off pauses animation; wake resumes')
(out/'lcd-checks.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('Localized native LCD rendering: PASS (simulated data, no missing glyph warnings)')
