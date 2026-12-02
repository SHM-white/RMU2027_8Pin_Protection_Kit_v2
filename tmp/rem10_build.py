from pathlib import Path
import io, re, html
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, KeepTogether
from reportlab.lib.styles import ParagraphStyle
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib import colors
from reportlab.lib.pagesizes import A4
from pypdf import PdfReader, PdfWriter

base=Path.cwd()
pdfmetrics.registerFont(TTFont('CJK',r'C:\Windows\Fonts\simhei.ttf'))
style=ParagraphStyle('body',fontName='CJK',fontSize=9.4,leading=15,wordWrap='CJK',spaceAfter=4)
heading=ParagraphStyle('title',fontName='CJK',fontSize=15,leading=22,spaceAfter=12,textColor=colors.HexColor('#133a58'))
intro=ParagraphStyle('intro',parent=style,textColor=colors.HexColor('#3a5365'),fontSize=9)
fragments=[]
for name in ['rem10_pages1-3.txt','rem10_pages4-7.txt']:
    fragments.append((base/'tmp'/name).read_text(encoding='utf-8-sig'))
content='\n'.join(fragments).replace('µ','μ').replace('−','-').replace('³','^3')
parts=re.split(r'(?m)^=== PAGE (\d+) ===\s*$', content)
pages={int(parts[i]):parts[i+1].strip() for i in range(1,len(parts),2)}
assert sorted(pages)==list(range(1,8)),list(pages)
writer=PdfWriter()
source=PdfReader(str(base/'datasheets'/'RECOM_REM10_10W_LowCap_Isolated_DCDC_Datasheet.pdf'))
for number in range(1,8):
    stream=io.BytesIO()
    doc=SimpleDocTemplate(stream,pagesize=A4,rightMargin=45,leftMargin=45,topMargin=45,bottomMargin=45)
    flow=[Paragraph(f'REM10 中英对照工作稿 / 原文第 {number} 页',heading),Paragraph('工作稿：中文和对应英文依次排列；部分表格及图纸内容尚未逐项翻译，随后附原始页。',intro),Spacer(1,8)]
    blocks=re.split(r'\n\s*\n',pages[number])
    for block in blocks:
        lines=[x.strip() for x in block.splitlines() if x.strip()]
        if not lines: continue
        pair=[Paragraph(html.escape(line),style) for line in lines]
        pair.append(Spacer(1,5))
        flow.append(KeepTogether(pair))
    doc.build(flow)
    stream.seek(0)
    for page in PdfReader(stream).pages: writer.add_page(page)
    writer.add_page(source.pages[number-1])
out=base/'output'/'pdf'/'RECOM_REM10_中英对照_工作稿.pdf'
out.parent.mkdir(parents=True,exist_ok=True)
with out.open('wb') as f: writer.write(f)
print(out, 'pages',len(writer.pages))
