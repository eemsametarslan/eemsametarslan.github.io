"""Regenerate the public project catalogue and pages from project-data.json.
Run with Python 3 from any directory. No external packages are required.
"""
from pathlib import Path
from html import escape
import json, re

ROOT = Path(__file__).resolve().parent.parent
CUSTOM = {"regulator-5v": "projects/buck-regulator/index.html", "regulator-3v3": "projects/regulator-3v3.html", "batarya-koruma": "projects/batarya-koruma.html", "hiz-radari": "projects/hiz-radari.html"}
data = json.loads((ROOT / "project-data.json").read_text(encoding="utf-8"))
index_path = ROOT / "index.html"
source = index_path.read_text(encoding="utf-8")
projects = data["projects"]
groups = data["groups"]
assert len({x["id"] for x in projects}) == len(projects), "Duplicate project IDs"
assert all(re.fullmatch(r"[a-z0-9-]+", x["id"]) for x in projects), "Invalid project ID"
assert all(x["group"] in ["featured"]+[g["id"] for g in groups] for x in projects), "Invalid category"
def esc(s):
    return escape(s, quote=True)
def bi(tag, obj, cls=None):
    return f'<{tag}'+(f' class="{cls}"' if cls else '')+f' data-en="{esc(obj["en"])}">{esc(obj["tr"])}</{tag}>'
def status(project):
    if not project.get("status"):
        return ""
    s=project["status"]
    key=s.get("key","design")
    assert key in ("design","simulation","research","prototype","complete")
    return bi("span",s,"project-stage stage-"+key)
def card(project):
    slug=project["id"]
    special=slug=="akilli-kavsak"
    return f'''      <article class="project{' research-card' if special else ''}">
        <div class="project-category-row">{bi("span",project["category"],"category")}{status(project)}</div>
        {bi("h3",project["title"])}
        {bi("p",project["description"])}
        <a class="project-link" href="{CUSTOM.get(slug, f'projects/{slug}.html')}"><span data-en="View project">Projeyi incele</span><span aria-hidden="true">↗</span></a>
      </article>'''
section='''  <section class="section shell" id="projects">
    <div class="section-heading"><h2 data-en="Selected projects">Seçili projeler</h2></div>
    <div class="project-grid featured-projects">
'''+ "\n".join(card(x) for x in projects if x["group"]=="featured")+'''
    </div>
    <div class="other-projects">
      <h3 class="subheading" data-en="Other projects">Diğer projeler</h3>
      <div class="project-filters" role="group" aria-label="Proje kategorileri" data-en-label="Project categories">
'''
for i,g in enumerate(groups):
    key=g["id"]; label=g["label"]
    section+=f'        <button type="button" data-project-filter="{key}" aria-pressed="{str(i==0).lower()}" aria-controls="group-{key}" data-en="{esc(label["en"])}">{esc(label["tr"])}</button>\n'
section+='      </div>\n'
for g in groups:
    key=g["id"]
    section+=f'      <div id="group-{key}" class="project-group" data-project-group="{key}">\n'
    section+=bi("h4",g["label"],"group-title")+'\n        <div class="other-project-grid">\n'+"\n".join(card(x) for x in projects if x["group"]==key)+'\n        </div>\n      </div>\n'
section+='    </div>\n  </section>\n\n'
a=source.index('  <section class="section shell" id="projects">')
b=source.index('  <section class="section shell" id="skills">',a)
source=source[:a]+section+source[b:]
index_path.write_text(source,encoding="utf-8")
head=source[:source.index('<main id="main">')]
head=head.replace('href="style.css?', 'href="../style.css?').replace('src="script.js?', 'src="../script.js?')
for anchor in ("home","about","experience","projects","skills","contact"):
    head=head.replace(f'href="#{anchor}"',f'href="../index.html#{anchor}"')
head=head.replace('href="../index.html#projects" data-en="Projects"', 'href="../index.html#projects" aria-current="page" data-en="Projects"')
footer=source[source.index('<footer class="shell footer">'):].replace('href="#home"','href="#main"')
for project in projects:
    if project["id"] in CUSTOM:
        continue
    slug=project["id"]; title=project["page_title"]; desc=project["description"]
    pagehead=head.replace('<title>Samet Arslan | Mühendislik Portföyü</title>',f'<title data-page-title-en="{esc(title["en"]+" | Samet Arslan")}">{esc(title["tr"]+" | Samet Arslan")}</title>')
    pagehead=re.sub(r'<meta name="description" content="[^"]*">',lambda _: f'<meta name="description" content="{esc(desc["tr"])}" data-description-en="{esc(desc["en"])}">',pagehead,count=1)
    sections=project.get("sections",[])
    ids=["overview"]+[s["id"] for s in sections]
    assert len(set(ids))==len(ids) and all(re.fullmatch(r"[a-z0-9-]+",i) for i in ids)
    page='''<main id="main" class="shell project-page">
      <a class="back-link" href="../index.html#projects" data-en="← Back to projects">← Projelere dön</a>
      <div class="project-page-layout">
        <aside class="project-toc">
          <nav aria-label="İçindekiler" data-en-label="Contents">
            <h2 data-en="Contents">İçindekiler</h2>
            <a href="#overview" aria-current="location" data-en="Overview">Proje özeti</a>
'''
    for s in sections:
        page+=f'            <a href="#{s["id"]}" data-en="{esc(s["title"]["en"])}">{esc(s["title"]["tr"])}</a>\n'
    page+='''          </nav>
        </aside>
        <div class="project-content">
          <header id="overview" class="project-page-header">
'''
    page+=f'            <div class="project-category-row">{bi("p",project["category"],"eyebrow")}{status(project)}</div>\n'
    page+=bi("h1",title)+"\n"+bi("p",desc,"project-page-lead")+"\n          </header>\n"
    for s in sections:
        page+=f'          <section id="{s["id"]}" class="project-page-section">\n'+bi("h2",s["title"])+"\n"
        for paragraph in s.get("paragraphs",[]):
            page+=bi("p",paragraph)+"\n"
        page+='          </section>\n'
    page+='        </div>\n      </div>\n</main>\n'
    (ROOT/"projects"/f"{slug}.html").write_text(pagehead+page+footer,encoding="utf-8")
print(f"Updated {len(projects)} project pages.")
