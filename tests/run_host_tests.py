"""Run the production-linked host suites with a native C11 compiler."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
os.chdir(ROOT)
gfx = sorted(str(x) for x in Path('components/wf_graphics/src').glob('*.c'))
suites = {
    'wf_trace': ['main/wf_frame_trace.c'],
    'wf_swipe': ['main/wf_swipe_arb.c', 'main/wf_slide.c'],
    'wf_graphics': gfx,
    'wf_m37': ['main/wf_swipe_arb.c', 'main/wf_slide.c'] + gfx,
    'wf_scroll_guard': ['main/wf_scroll_guard.c'],
    'wf_launcher_cache': ['main/wf_launcher_cache.c'],
    'wf_launcher_direct': ['main/wf_launcher_direct.c', 'main/wf_launcher_cache.c'],
    'display_tx': ['main/display_co5300.c'],
    'max17048': ['main/max17048.c'],
    'lsm6dso': ['main/lsm6dso.c'],
    'panel': [],
}
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--sanitize', action='store_true', help='Linux GCC with ASan and UBSan')
args = parser.parse_args()
cc = os.environ.get('CC', 'gcc')
flags = ['-std=c11', '-Wall', '-Wextra', '-O2', '-Imain', '-Itests/mock_esp',
         '-Icomponents/wf_graphics/include']
if args.sanitize:
    flags += ['-fsanitize=address,undefined', '-fno-sanitize-recover=all',
              '-fno-omit-frame-pointer', '-no-pie']
with tempfile.TemporaryDirectory() as tmp:
    # Compile the exact transition logic against fault-injecting peripherals.
    src = Path('main/ui_integration.c').read_text(encoding='utf-8')
    types = src[src.index('typedef enum { PANEL_SLEEP'):src.index('} panel_request_t;')+len('} panel_request_t;')]
    body = src[src.index('static bool panel_drain(void) {'):src.index('static bool service_panel_request(void) {')]
    Path(tmp, 'panel_under_test.inc').write_text(types+'\n'+body, encoding='utf-8')
    for name, sources in suites.items():
        print(f'--- {name}', flush=True)
        exe = Path(tmp, name+'.exe')
        subprocess.run([cc, *flags, '-I'+tmp, f'tests/test_{name}.c', *sources,
                        '-lm', '-o', str(exe)], check=True)
        subprocess.run([str(exe)], check=True)
print(f'{len(suites)} suites passed')
