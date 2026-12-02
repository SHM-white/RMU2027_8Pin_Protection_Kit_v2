from reportlab.pdfgen import canvas
from reportlab.lib.pagesizes import A4
from reportlab.lib.units import mm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, PageBreak, Image, KeepTogether
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.enums import TA_CENTER
from reportlab.lib.colors import HexColor
from pathlib import Path
from xml.sax.saxutils import escape

root=Path(r'D:\Documents\source\RMU2027_8Pin_Protection_Kit_v2')
out=root/'output/pdf/Mornsun_URB_YMD_10WR3_中英对照.pdf'
pdfmetrics.registerFont(TTFont('SimHei',r'C:\Windows\Fonts\simhei.ttf'))
cn=ParagraphStyle('cn',fontName='SimHei',fontSize=9.3,leading=15,spaceAfter=3,wordWrap='CJK')
en=ParagraphStyle('en',fontName='Helvetica',fontSize=9.2,leading=13,spaceAfter=10)
title=ParagraphStyle('title',fontName='SimHei',fontSize=16,leading=22,spaceAfter=14,textColor=HexColor('#123d64'))
sub=ParagraphStyle('sub',fontName='SimHei',fontSize=12,leading=17,spaceBefore=8,spaceAfter=8,textColor=HexColor('#123d64'))
items={
1:[
('URA_YMD-10WR3 和 URB_YMD-10WR3 系列：10W，超宽电压输入，隔离稳压正负双路/单路输出，DIP 封装 DC-DC 模块电源。','URA_YMD-10WR3 and URB_YMD-10WR3 series: 10 W isolated, regulated single-output or positive/negative dual-output DC-DC modules in DIP packages, with an ultra-wide input voltage range.'),
('产品特点：4:1 超宽输入电压范围；效率高达 88%；空载功耗低至 0.12W；隔离电压 1500VDC；输入欠压以及输出短路、过流、过压保护；工作温度 -40℃ 至 +85℃；裸机满足 CISPR32/EN55032 Class A。','Features: ultra-wide 4:1 input range; efficiency up to 88%; no-load power consumption as low as 0.12 W; 1500 VDC isolation; input undervoltage protection and output short-circuit, overcurrent and overvoltage protection; -40 °C to +85 °C operating temperature; the standalone module meets CISPR32/EN55032 Class A.'),
('A2S 接线式和 A4S TS35 导轨式型号具有输入防反接功能；符合 EN50155 认证标准；采用国际标准引脚方式。','A2S terminal-connection and A4S TS35 DIN-rail models provide input reverse-polarity protection; the series complies with EN50155 certification standards and uses an international standard pinout.'),
('本系列广泛应用于工控、电力、仪器仪表、通信、铁路等领域。','The series is widely used in industrial control, electric power, instrumentation, communications, railways and related fields.'),
('选型表列示认证、产品型号、输入电压标称值及范围、最大输入电压、输出电压、最大及最小输出电流、满载效率的最小/典型值和最大容性负载。型号和全部数值见紧随的原始页面。','The selection table lists certification, model, nominal input voltage and range, maximum input voltage, output voltage, maximum/minimum output current, minimum/typical full-load efficiency, and maximum capacitive load. See the following original page for every model and numerical value.')],
2:[
('选型表续：型号、输入与输出额定值和效率数据见紧随的原始页面。','Selection table continued: refer to the following original page for model numbers, input and output ratings, and efficiency values.'),
('注1：型号后缀 H 表示带散热片封装；A2S 表示接线式封装拓展；A4S 表示导轨式封装拓展。','Note 1: suffix H denotes a heat-sink package; A2S denotes the terminal-connection package extension; A4S denotes the DIN-rail package extension.'),
('注2：A2S 和 A4S 型号具有输入防反接保护，其输入电压范围下限和启动电压比卧式封装型号高 1VDC。','Note 2: because A2S and A4S models include input reverse-polarity protection, the lower input voltage limit and start-up voltage are 1 VDC higher than for horizontal-package models.'),
('注3：输入电压不能超过表中最大值，否则可能造成永久性不可恢复损坏。','Note 3: do not exceed the maximum input voltage shown; permanent, irreversible damage may result.'),
('注4：效率值在标称输入电压和额定输出负载下测得。A2S 和 A4S 型号因具有输入反接保护，效率最小值大于表列 Min. 减 2 即为合格。','Note 4: efficiency is measured at nominal input voltage and rated output load. For A2S and A4S models, which include input reverse-polarity protection, a minimum efficiency greater than the listed Min. minus 2 is acceptable.'),
('注5：正、负两路输出的容性负载相同。注6：带星号产品需在输入端外加电容，传导骚扰才能满足 CISPR32/EN55032 Class A。','Note 5: the positive and negative outputs have equal capacitive loads. Note 6: starred models require an external input capacitor to meet CISPR32/EN55032 Class A conducted-emission requirements.'),
('输入特性：表格列示满载/空载输入电流、反射纹波电流、最大 1 秒冲击电压、启动电压、输入欠压保护、启动时间、输入滤波类型和热插拔支持情况。全部条件及数值见紧随的原始页面。','Input specifications: the table gives full-load/no-load input current, reflected ripple current, surge voltage for a maximum of 1 second, start-up voltage, input undervoltage protection, start-up time, input filter type and hot-plug support. See the following original page for all conditions and values.'),
('输入滤波为 π 型；不支持热插拔。','Input filtering is a pi filter; hot plugging is not supported.')],
3:[
('遥控脚 Ctrl：悬空或接 TTL 高电平（3.5-12VDC）时模块开启；接 GND 或低电平（0-1.2VDC）时关断。关断输入电流典型值 6mA、最大值 10mA。Ctrl 电压相对于输入 GND。','Remote-control pin Ctrl: the module is on when Ctrl is open or at TTL high (3.5-12 VDC), and off when connected to GND or driven low (0-1.2 VDC). Shutdown input current is 6 mA typical and 10 mA maximum. Ctrl voltage is relative to input GND.'),
('输出特性：输出电压精度、线性调节率、负载调节率、交叉调节率、瞬态恢复时间及响应偏差、温度漂移、纹波噪声以及保护阈值的条件和数值见紧随的原始页面。短路保护可持续、自恢复。','Output specifications: see the following original page for the conditions and values for output voltage accuracy, line and load regulation, cross regulation, transient recovery time and response deviation, temperature coefficient, ripple and noise, and protection thresholds. Short-circuit protection is continuous and self-recovering.'),
('注1：±5VDC、±9VDC 输出型号在 0%-5% 负载时，输出电压精度最大为 ±5%。注2：按 0%-100% 负载测试时，负载调整率指标为 ±5%。','Note 1: for ±5 VDC and ±9 VDC output models, maximum output voltage accuracy is ±5% at 0%-5% load. Note 2: when tested over 0%-100% load, the load-regulation specification is ±5%.'),
('注3：0%-5% 负载时纹波与噪声不超过 5%Vo；采用平行线法测试，具体操作见《DC-DC（宽压）模块电源应用指南》。','Note 3: at 0%-5% load, ripple and noise are no greater than 5% of Vo. The parallel-wire test method is used; see the DC-DC wide-input module power supply application guide for details.'),
('通用特性：输入对输出隔离电压 1500VDC，测试 1 分钟、漏电流小于 1mA；500VDC 测试电压下绝缘电阻至少 1000MΩ；隔离电容典型值 1000pF（100kHz/0.1V）。','General specifications: input-to-output isolation voltage is 1500 VDC for one minute with leakage below 1 mA; insulation resistance is at least 1000 MΩ at 500 VDC; typical isolation capacitance is 1000 pF at 100 kHz/0.1 V.'),
('工作温度 -40℃ 至 +85℃，见图1；存储温度 -55℃ 至 +125℃；无凝结存储湿度 5%-95%RH；引脚距外壳 1.5mm 处耐焊接温度 +300℃、10 秒；振动符合 IEC/EN 61373 车体 1B 级。','Operating temperature is -40 °C to +85 °C (see Figure 1); storage temperature is -55 °C to +125 °C; non-condensing storage humidity is 5%-95% RH; soldering resistance is +300 °C for 10 seconds at a point 1.5 mm from the case; vibration complies with IEC/EN 61373, category 1, class B, body mounted.'),
('PWM 模式开关频率典型值 350kHz；按 MIL-HDBK-217F、25℃ 测得平均无故障时间为 1000 千小时。本系列采用降频技术，上述频率为满载测试值；负载降至 50% 以下时频率随负载减小而降低。','Typical switching frequency in PWM mode is 350 kHz; MTBF is 1000 thousand hours per MIL-HDBK-217F at 25 °C. Frequency reduction is used: the specified frequency is measured at full load, and falls with load below 50%.'),
('物理特性：铝合金外壳，自然空冷；各种封装尺寸及重量见紧随的原始页面。','Physical specifications: aluminum-alloy case and natural convection cooling. See the following original page for package dimensions and weights.')],
4:[
('EMC 特性：传导和辐射骚扰裸机满足 CISPR32/EN55032 Class A；采用图3第②部分推荐电路可满足 Class B。','EMC: conducted and radiated emissions of the standalone module meet CISPR32/EN55032 Class A; the recommended circuit in Figure 3, part ②, enables Class B compliance.'),
('常规 EMS 项目包括静电放电、辐射抗扰度、脉冲群、浪涌、传导抗扰度以及电压暂降、跌落和短时中断；各标准、测试等级及性能判据见原表。','General EMS tests include electrostatic discharge, radiated immunity, electrical fast transient, surge, conducted immunity, and voltage dips, drops and short interruptions. Refer to the original table for standards, test levels and performance criteria.'),
('EN50155 EMC 表列出 EN50121-3-2 及 EN55016-2-1 的传导和辐射骚扰限值，以及静电放电、辐射、脉冲群、浪涌和传导抗扰度测试条件与判据。','The EN50155 EMC table gives conducted and radiated emission limits under EN50121-3-2 and EN55016-2-1, and test conditions and criteria for ESD, radiated, fast-transient, surge and conducted immunity.'),
('产品特性曲线见图1及本页原始图表。','Product characteristic curves are shown in Figure 1 and the original charts on this page.')],
5:[
('设计参考：1. 应用电路。本系列所有 DC/DC 转换器出厂前均按图2推荐的测试电路测试。','Design reference: 1. Application circuit. Every DC/DC converter in this series is tested before shipment using the recommended test circuit in Figure 2.'),
('如需进一步减少输入输出纹波，可增大外接输入/输出电容 Cin、Cout，或选用等效串联阻抗较小的电容；但容值不得超过该产品最大容性负载。','To reduce input and output ripple further, increase external capacitors Cin and Cout or use capacitors with lower equivalent series impedance; capacitance must not exceed the product’s maximum capacitive load.'),
('图2分别给出正负双路和单路连接方式，以及不同输入/输出电压对应的推荐 Cin 和 Cout；具体数值见原表。','Figure 2 shows connections for positive/negative dual-output and single-output modules and the recommended Cin and Cout for each input/output voltage; values are in the original table.'),
('2. EMC 解决方案推荐电路见图3。图3第①部分用于 EMS 测试，第②部分用于 EMI 滤波，可依据需求选择。保险丝依据实际输入电流选择；其他器件型号和数值见原表。','2. The recommended EMC solution is shown in Figure 3. Part ① is used for EMS testing and part ② for EMI filtering; select as required. Choose the fuse according to actual input current; see the original table for other components and values.'),
('3. 本产品不支持输出并联升功率。4. 更多信息请参见 www.mornsun.cn 的 DC-DC 应用笔记。','3. Outputs must not be paralleled to increase power. 4. For further information see the DC-DC application notes at www.mornsun.cn.')],
6:[('卧式封装（不带散热片）外观尺寸及建议印刷版图。图中尺寸、引脚编号及方向以原图为准。','Horizontal package without heat sink: mechanical dimensions and recommended PCB layout. Refer to the original drawings for dimensions, pin numbers and orientation.')],
7:[('卧式封装（带散热片）外观尺寸及建议印刷版图。','Horizontal package with heat sink: mechanical dimensions and recommended PCB layout.'),('URA_YMD-10WR3A2S 和 URB_YMD-10WR3A2S 外观尺寸。图中尺寸及接线端编号以原图为准。','URA_YMD-10WR3A2S and URB_YMD-10WR3A2S mechanical dimensions. Refer to the original drawing for dimensions and terminal numbering.')],
8:[('URA_YMD-10WR3A4S 和 URB_YMD-10WR3A4S 外观尺寸。','URA_YMD-10WR3A4S and URB_YMD-10WR3A4S mechanical dimensions.'),
('注1：包装信息参见《产品出货包装信息》，包装编号 58210003（卧式封装）、58220022（A2S/A4S 封装）。','Note 1: for packaging information see Product Shipping Packaging Information. Package numbers are 58210003 (horizontal package) and 58220022 (A2S/A4S packages).'),
('注2：最大容性负载均在输入电压范围内、满负载条件下测试。','Note 2: maximum capacitive load is tested over the input voltage range at full load.'),
('注3：除特别说明外，指标在 Ta=25℃、湿度低于 75%RH、标称输入电压和额定输出负载下测得。','Note 3: unless otherwise specified, specifications are measured at Ta = 25 °C, humidity below 75% RH, nominal input voltage and rated output load.'),
('注4：所有指标测试方法均依据本公司企业标准。注5：本公司可提供定制产品，详情请联系技术人员。','Note 4: all specification test methods follow the company’s internal standards. Note 5: customized products are available; contact the technical staff for details.'),
('注6：产品涉及的法律法规见“产品特点”和“EMC 特性”。注7：产品报废后应按照 ISO 14001 和相关环境法律法规分类存放，并交有资质的单位处理。','Note 6: see Features and EMC Specifications for applicable laws and regulations. Note 7: after disposal, sort and store products in accordance with ISO 14001 and relevant environmental laws and have them processed by a qualified organization.'),
('广州金升阳科技有限公司；地址：广东省广州市黄埔区南云四路8号；电话：86-20-38601850；传真：86-20-38601272；电子邮箱：sales@mornsun.cn。','Guangzhou Mornsun Technology Co., Ltd.; No. 8 Nanyun 4th Road, Huangpu District, Guangzhou, Guangdong, China; telephone: +86-20-38601850; fax: +86-20-38601272; email: sales@mornsun.cn.')]
}

doc=SimpleDocTemplate(str(out),pagesize=A4,rightMargin=17*mm,leftMargin=17*mm,topMargin=15*mm,bottomMargin=15*mm,title='Mornsun URA/URB 10WR3 bilingual')
story=[Paragraph('URA / URB 10WR3 中英对照',title),Paragraph('原始手册为中文。以下按原页给出中文及英文对应说明，并保留完整原始页供核对表格数值、曲线和机械图。英文并未逐格覆盖原始表格或图内所有标签。',cn),Paragraph('The source manual is in Chinese. Chinese and English explanatory passages are arranged by source page; complete source pages are retained for numerical tables, curves and mechanical drawings. The English does not translate every table cell or label within figures.',en)]
for p,rows in items.items():
    story.append(Paragraph(f'原手册第 {p} 页 / Source page {p}',sub))
    for a,b in rows:
        story.append(KeepTogether([Paragraph(escape(a),cn),Paragraph(escape(b),en)]))
    story.append(PageBreak())
    img=root/f'tmp/pdfs/mornsun10/src-{p}.png'
    if not img.exists(): img=root/f'tmp/pdfs/mornsun10/src-{p:02}.png'
    # Available frame size is 176 x 267 mm; preserve original page aspect ratio.
    from PIL import Image as PILImage
    with PILImage.open(img) as im: w,h=im.size
    mw,mh=174*mm,260*mm
    scale=min(mw/w,mh/h)
    story.append(Image(str(img),width=w*scale,height=h*scale))
    if p!=8: story.append(PageBreak())
def footer(c,d):
    c.setFont('Helvetica',8); c.setFillColor(HexColor('#777777')); c.drawRightString(193*mm,8*mm,str(d.page))
doc.build(story,onFirstPage=footer,onLaterPages=footer)
print(out)
