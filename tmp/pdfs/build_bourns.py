from pathlib import Path
from xml.sax.saxutils import escape
import re
from reportlab.lib import colors
from reportlab.lib.enums import TA_LEFT
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, KeepTogether
from pypdf import PdfReader, PdfWriter

root = Path(__file__).resolve().parents[2]
src = root / 'datasheets/Bourns_SMBJ_Series_SMBJ33CA_SMBJ15A_TVS_Datasheet.pdf'
tmp = root / 'tmp/pdfs'
out = root / 'output/pdf/Bourns_SMBJ_中英对照_工作稿.pdf'
pdfmetrics.registerFont(TTFont('Chinese', r'C:\Windows\Fonts\simhei.ttf'))
cn = ParagraphStyle('cn', fontName='Chinese', fontSize=10, leading=16, spaceAfter=3, wordWrap='CJK')
en = ParagraphStyle('en', fontName='Chinese', fontSize=9, leading=13, spaceAfter=9, textColor=colors.HexColor('#374151'), wordWrap='CJK')
title = ParagraphStyle('title', parent=cn, fontSize=16, leading=23, spaceAfter=12, textColor=colors.HexColor('#17365d'))
pages = {}
for name in ['bourns_1_3.txt', 'bourns_4_6.txt']:
    section = None
    for line in (tmp/name).read_text(encoding='utf-8').splitlines():
        line = line.strip()
        m = re.match(r'【第\s*(\d+)\s*页】', line)
        if m:
            section = int(m.group(1)); pages.setdefault(section, [])
        elif section and ' / ' in line:
            a,b = line.split(' / ', 1)
            a = a.replace('®', '(R)').replace('µ', 'μ')
            b = b.replace('®', '(R)').replace('µ', 'μ')
            pages[section].append((a,b))

writer = PdfWriter()
reader = PdfReader(src)
for i in range(1, 7):
    part = tmp / f'bourns_translation_{i}.pdf'
    story = [Paragraph(f'SMBJ 数据手册：第 {i} 页中英对照', title)]
    if i == 1:
        story += [Paragraph('工作稿：按原页排列。数值表、曲线和图形保留在紧随译文的原始页面；表头及图示说明见译文。', cn), Spacer(1,8)]
    if not pages.get(i):
        story.append(Paragraph('本页尚未完成翻译。', cn))
    for zh, eng in pages.get(i, []):
        story.append(Paragraph(escape(zh), cn))
        story.append(Paragraph(escape(eng), en))
    doc = SimpleDocTemplate(str(part), pagesize=A4, leftMargin=48, rightMargin=48, topMargin=48, bottomMargin=48, title='SMBJ 中英对照工作稿')
    doc.build(story)
    for page in PdfReader(part).pages:
        writer.add_page(page)
    writer.add_page(reader.pages[i-1])
with out.open('wb') as f:
    writer.write(f)
print(out)
print('paired sections', {i:len(pages.get(i, [])) for i in range(1,7)})
