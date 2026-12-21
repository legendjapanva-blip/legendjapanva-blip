"""Dev-time only (not part of the generator): renders SMIL SVG frames with Chromium.
usage: render_frames.py in.svg outdir fps seconds [scale]"""
import sys, os
from playwright.sync_api import sync_playwright
src, out, fps, secs = sys.argv[1], sys.argv[2], int(sys.argv[3]), float(sys.argv[4])
os.makedirs(out, exist_ok=True)
with sync_playwright() as p:
    b = p.chromium.launch()
    pg = b.new_page(device_scale_factor=1)
    pg.goto("file://" + os.path.abspath(src))
    dims = pg.evaluate("(()=>{const s=document.documentElement;return [s.viewBox.baseVal.width,s.viewBox.baseVal.height]})()")
    pg.set_viewport_size({"width": int(dims[0]), "height": int(dims[1])})
    pg.evaluate("document.documentElement.pauseAnimations()")
    for i in range(int(fps * secs)):
        pg.evaluate(f"document.documentElement.setCurrentTime({i / fps})")
        pg.screenshot(path=f"{out}/f{i:04d}.png")
    b.close()
print("frames:", len(os.listdir(out)))
