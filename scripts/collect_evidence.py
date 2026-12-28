"""Generate actual screenshot evidence and Arabic PDF after successful GLX rendering."""
import argparse, html, pathlib, shutil, subprocess
from PIL import Image
import markdown
p=argparse.ArgumentParser()
p.add_argument("--render",required=True)
p.add_argument("--out",required=True)
p.add_argument("--sha",required=True)
a=p.parse_args()
root=pathlib.Path(a.out); shots=root/"screenshots"/"final"; docs=root/"docs"
shots.mkdir(parents=True,exist_ok=True);docs.mkdir(parents=True,exist_ok=True)
names={0:"city",3:"pineapple-entrance",4:"pineapple-interior",5:"restaurant-entrance",6:"restaurant-dining",7:"restaurant-kitchen",10:"park-wheel",11:"park-carousel",13:"park-booth",14:"harbor",15:"harbor-office",16:"cockpit",18:"mirror",28:"rocket-launch",30:"register",33:"curtains",41:"trench-entrance",42:"trench-interior",43:"flight-restaurant",44:"flight-pineapple",45:"flight-park"}
figures=[]
for idx,name in names.items():
 src=pathlib.Path(a.render)/f"preview-{idx}.ppm"
 with Image.open(src) as im:
  im.thumbnail((1000,700))
  path=shots/f"{idx:02d}-{name}.jpg"
  im.convert("RGB").save(path,quality=86,optimize=True)
 figures.append(f'<figure><img src="{path.resolve().as_uri()}"><figcaption>{idx:02d} - {html.escape(name)}</figcaption></figure>')
text=pathlib.Path("docs/FINAL_REPORT_AR.md").read_text(encoding="utf-8")
body=markdown.markdown(text,extensions=["tables","fenced_code"])
css="""@page{size:A4;margin:16mm;@bottom-left{content:"BikiniBottom-Legacy V1.0";font-size:9pt;color:#536c74}@bottom-right{content:counter(page);font-size:9pt}}body{font-family:'Noto Sans Arabic',sans-serif;direction:rtl;font-size:10pt;line-height:1.75;color:#17333d}h1,h2,h3{color:#125267}h1{font-size:23pt}h2{font-size:16pt;border-bottom:1px solid #b0c5ca;padding-bottom:4px}table{width:100%;border-collapse:collapse;font-size:9pt}td,th{padding:5px;border-bottom:1px solid #bcced2}th{background:#e8f1f3}pre{direction:ltr;text-align:left;background:#e8f1f3;padding:10px;font-size:8pt;white-space:pre-wrap}figure{display:inline-block;width:47%;margin:1%;break-inside:avoid}img{width:100%;height:auto}figcaption{font-size:9pt;direction:ltr;text-align:center}.gallery{break-before:page}"""
doc=f'<!doctype html><html lang="ar" dir="rtl"><meta charset="utf-8"><style>{css}</style><body>{body}<section class="gallery"><h2>لقطات V1.0 الفعلية</h2><p>تم توليد هذه الصور من المحرك في حاضنة GLX بعد اختبار البناء. الالتزام: <span dir="ltr">{html.escape(a.sha)}</span>. ليست دليلاً على اختبار لوحة المفاتيح أو الصوت على جهاز المستخدم.</p>{"".join(figures)}</section></body></html>'
tmp=root/"report.html";tmp.write_text(doc,encoding="utf-8")
subprocess.run(["weasyprint",str(tmp),str(docs/"FINAL_REPORT_AR.pdf")],check=True)
(shots/"SOURCE_COMMIT.txt").write_text(a.sha+"\n",encoding="utf-8")
print("Generated",len(figures),"current screenshots and Arabic PDF.")
