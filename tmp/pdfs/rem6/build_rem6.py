from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.enums import TA_LEFT
from reportlab.lib import colors
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.pagesizes import A4
from pypdf import PdfReader, PdfWriter
from pathlib import Path
from xml.sax.saxutils import escape

root=Path.cwd(); tmp=root/'tmp/pdfs/rem6'; out=root/'output/pdf/RECOM_REM6_中英对照_工作稿.pdf'; src=root/'datasheets/RECOM_REM6_LowCap_Isolated_DCDC_Datasheet.pdf'
pdfmetrics.registerFont(TTFont('ZH',r'C:\Windows\Fonts\simhei.ttf'))
pdfmetrics.registerFont(TTFont('EN',r'C:\Windows\Fonts\arial.ttf'))
heading=ParagraphStyle('h',fontName='ZH',fontSize=15,leading=20,textColor=colors.HexColor('#173C5B'),spaceAfter=12)
cn=ParagraphStyle('cn',fontName='ZH',fontSize=9.5,leading=14,spaceAfter=2,wordWrap='CJK')
en=ParagraphStyle('en',fontName='EN',fontSize=8.7,leading=12,textColor=colors.HexColor('#475569'),spaceAfter=7,wordWrap='CJK')
notes=ParagraphStyle('notes',fontName='ZH',fontSize=8,leading=12,textColor=colors.HexColor('#475569'),spaceAfter=12,wordWrap='CJK')
# Paragraph pairs follow the source page order. Numerical selection tables and engineering drawings are retained intact in the original immediately following each page's translation.
pages=[
[
('REM6 医用稳压 DC/DC 转换器，6 W；2:1 和 4:1 输入范围；DIP24 封装；单路及双路输出。','REM6 medical regulated DC/DC converter, 6 W; 2:1 and 4:1 input ranges; DIP24 package; single and dual output.'),
('特点：用于 250 VAC 工作电压的加强绝缘；电气间隙和爬电距离 8 mm；输入至输出 5 kVAC、2 MOPP 隔离；患者漏电流 2 µA；工业标准引脚排列；2:1 和 4:1 宽输入范围。','Features: reinforced insulation for 250 VAC working voltage; 8 mm clearance and creepage; 5 kVAC input-to-output, 2 MOPP isolation; 2 µA patient leakage current; industry-standard pinout; 2:1 and 4:1 wide input range.'),
('认证与符合性：IEC/EN 60601-1、CSA/CAN C22.2 60601-01、ANSI/AAMI ES60601-1、EN 55011；符合 ERP、REACH、RoHS2+。','Certified to IEC/EN 60601-1, CSA/CAN C22.2 60601-01, ANSI/AAMI ES60601-1 and EN 55011; ERP, REACH and RoHS2+ compliant.'),
('说明：REM6 医疗级稳压 DC/DC 转换器采用加强绝缘，隔离耐压为 5 kVAC、1 分钟，漏电流低至 2 µA；通过 60601-1 第三版认证，支持 250 VAC 连续工作。','The REM6 series of medical grade regulated DC/DC converters features reinforced 5 kVAC/1 minute isolation with low 2 µA leakage and are 60601-1 3rd Ed. certified for 250 VAC continuous working.'),
('紧凑型 DIP24 封装提供高精度稳压单路或双路输出，即使空载也能稳压。输出具有短路和过载保护。产品有两种引脚排列，并可选配外部控制引脚，待机功耗低至 12.5 mW。转换器通过 CB、IEC/EN 和 ANSI/AAMI 标准认证，并带有 UL 标志。','The compact DIP24 package offers tightly regulated single and dual outputs, even under no-load conditions. The outputs are short circuit and overload protected. The converters are available in two different pinning options and optionally with an external control pin for standby consumption as low as 12.5 mW. The converters are fully certified to CB, IEC/EN and ANSI/AAMI standards and carry the UL mark.'),
('型号编码：REM6 - 输入电压 - 输出电压 - 单路或双路 - 输入类型 / 引脚排列 / 控制选项。','Model numbering: REM6 - input voltage - output voltage - single or dual - input type / pinning / CTRL option.'),
('注 1：4:1 输入电压类型添加 W，参见注 2。2:1 输入：05 对应 4.5–9 V，12 对应 9–18 V，24 对应 18–36 V，48 对应 36–75 V。4:1 输入：24 对应 9–36 V，48 对应 18–75 V。','Note 1: for 4:1 input voltage type add W, see Note 2. 2:1: 05 = 4.5–9 Vin; 12 = 9–18 Vin; 24 = 18–36 Vin; 48 = 36–75 Vin. 4:1: 24 = 9–36 Vin; 48 = 18–75 Vin.'),
('注 2：标准 2:1 输入范围不加后缀；4:1 输入范围加 W。注 3：A 后缀表示 A 引脚排列，C 后缀表示 C 引脚排列；详情见封装和引脚排列。注 4：CTRL 后缀表示控制引脚选项，仅适用于 A 引脚排列，C 引脚排列不可用。','Note 2: blank for standard 2:1 input voltage range; W suffix for 4:1 input voltage range. Note 3: A suffix for A pinning; C suffix for C pinning; refer to package style and pinning. Note 4: CTRL suffix for control pin option, for A pinning only; not available for C pinning.'),
('示例：REM6-0512D/A：2:1 输入、4.5–9 Vin、±12 Vout、A 引脚排列，无控制引脚；REM6-1215S/C：2:1 输入、9–18 Vin、15 Vout、C 引脚排列，无控制引脚；REM6-4815SW/A/CTRL：4:1 输入、36–75 Vin、15 Vout、A 引脚排列，带控制引脚；REM6-243.3SW/C：4:1 输入、9–36 Vin、3.3 Vout、C 引脚排列，无控制引脚。','Examples: REM6-0512D/A = 2:1 input, 4.5–9 Vin, ±12 Vout, pinout A, without control pin; REM6-1215S/C = 2:1 input, 9–18 Vin, 15 Vout, pinout C, without control pin; REM6-4815SW/A/CTRL = 4:1 input, 36–75 Vin, 15 Vout, pinout A with control pin; REM6-243.3SW/C = 4:1 input, 9–36 Vin, 3.3 Vout, pinout C, without control pin.'),
('选型表列名依次为：型号、标称输入电压 [VDC]、输出电压 [VDC]、输出电流 [mA]、典型效率 [%]、最大容性负载 [µF]。逐型号数据见紧随其后的原文表格。','Selection guide columns: part number, nominal input voltage [VDC], output voltage [VDC], output current [mA], typical efficiency [%], maximum capacitive load [µF]. Model-by-model values are retained in the original table following this translation.')
],
[
('规格测试条件：环境温度 25°C、标称输入电压、满载并预热后测量。以下各参数的最小值、典型值、最大值及条件见原文表格。','Specifications measured at Ta = 25°C, nominal input voltage, full load and after warm-up. Conditions and minimum, typical and maximum values are in the original table.'),
('基本特性表：绝对最大输入电压（最长 3 秒）；欠压锁定；启动时间（恒定阻性负载，上电或远程开/关）；远程开/关（以 -Vin 引脚为参考）；DC/DC 开启、关闭；CTRL 引脚电流；远程关闭输入电流；内部工作频率；输出纹波和噪声（带宽限制 20 MHz）。','Basic characteristics: absolute maximum input voltage (3 seconds maximum); under-voltage lockout; start-up time (constant resistive load, power-up or remote ON/OFF); remote ON/OFF referenced to -Vin; DC/DC ON and OFF; CTRL pin current; remote OFF input current; internal operating frequency; output ripple and noise (20 MHz bandwidth limited).'),
('输出纹波和噪声的测试电容：3.3 V 和 5 V 输出使用 10 µF/25 V X7R MLCC；12 V 和 15 V 输出使用 10 µF/25 V X7R MLCC；24 V 输出使用 4.7 µF/50 V X7R MLCC。','Ripple/noise test capacitors: 10 µF/25 V X7R MLCC for 3.3 V and 5 V output; 10 µF/25 V X7R MLCC for 12 V and 15 V output; 4.7 µF/50 V X7R MLCC for 24 V output.'),
('稳压特性：输出精度；线性调整率（输入由最低至最高，分别列示单路与双路）；负载调整率（空载至满载，分别列示单路与双路）；交叉调整率（仅双路，非对称负载 25% / 满载）；瞬态响应（负载阶跃变化 25%）。','Regulations: output accuracy; line regulation (low line to high line, single and dual); load regulation (no load to full load, single and dual); cross regulation (asymmetrical load 25% / full load, dual output only); transient response (25% load step change).'),
('图：REM6-1212D 效率与负载的关系；横轴为负载 [%]，纵轴为效率 [%]。','Graph: efficiency versus load for REM6-1212D; horizontal axis load [%], vertical axis efficiency [%].')
],
[
('保护：短路保护（SCP）连续工作、自动恢复；过载保护（OLP）采用打嗝模式，典型值为额定输出电流的 150%。单路和双路各输出电压对应的输出过压保护（OVP）阈值见原表。','Protections: short circuit protection (SCP), continuous, auto-recovery; overload protection (OLP), hiccup mode, 150% of rated output current typical. Output overvoltage protection (OVP) thresholds for single and dual output voltages are listed in the original table.'),
('输入至输出隔离电压：5 kVAC / 1 分钟；工作电压：250 VAC / 连续。隔离电容：典型值 12 pF，最大值 17 pF；漏电流：240 VAC、60 Hz 下 2 µA。绝缘等级：加强绝缘；保护措施：2 MOPP；医疗器械分类：内置电源。','Isolation voltage input to output: 5 kVAC / 1 minute; working voltage: 250 VAC / continuous. Isolation capacitance: 12 pF typical, 17 pF maximum; leakage current: 2 µA at 240 VAC, 60 Hz. Insulation grade: reinforced; means of protection: 2 MOPP; medical device classification: built-in power supply.'),
('输入至输出的内部电气间隙和爬电距离 ≥8 mm；外部电气间隙和爬电距离：C 引脚排列 >19.72 mm，A 引脚排列 >14.64 mm。','Internal clearance and creepage, input to output: ≥8 mm; external clearance and creepage: C pinning >19.72 mm; A pinning >14.64 mm.'),
('注 5：本电源模块内部未设置保险丝，输入线路必须始终使用保险丝。推荐慢断保险丝：2:1 输入时，5 V 用 T2.5A、12 V 用 T1.25A、24 V 用 T0.63A、48 V 用 T0.315A；4:1 输入时，24 V 用 T1.25A、48 V 用 T0.63A。','Note 5: This power module is not internally fused. An input line fuse must always be used. Recommended slow-blow fuse: 2:1 input: 5 V T2.5A, 12 V T1.25A, 24 V T0.63A, 48 V T0.315A; 4:1 input: 24 V T1.25A, 48 V T0.63A.'),
('环境参数：最大外壳温度范围 -40°C 至 +105°C；最大环境温度范围见下文热计算；温度系数典型值 0.02%/K；自然对流 0.1 m/s 时热阻 18 K/W；工作海拔 5000 m；工作湿度 5%–95% RH，最大值，非凝露；污染等级 PD2。','Environmental: maximum case temperature range -40°C to +105°C; maximum ambient temperature range see thermal calculation below; temperature coefficient 0.02%/K typical; thermal impedance 18 K/W at natural convection 0.1 m/s; operating altitude 5000 m; operating humidity 5%–95% RH maximum, non-condensing; pollution degree PD2.'),
('平均无故障时间（MTBF）：按 MIL-HDBK-217F、G.B.、+25°C，4718 × 10³ 小时；热冲击和振动均按 MIL-STD-810F 标准。','MTBF: 4718 × 10³ hours according to MIL-HDBK-217F, G.B., +25°C; thermal shock and vibration according to MIL-STD-810F.')
],
[
('安全与认证：医疗电气设备安全和基本性能通用要求；医疗电气设备安全和基本性能通用要求（CB 体系）；EAC；RoHS2。相应报告编号和标准版本见原表。','Safety and certifications: medical electrical equipment, general requirements for safety and essential performance; the same requirements under the CB Scheme; EAC; RoHS2. Report/file numbers and standard editions are in the original table.'),
('热计算：环境温度 Tamb = 外壳温度 Tcase - 温升 Tover；温升 Tover = 热阻 Rth × 内部损耗 Pdiss；内部损耗 Pdiss = 设定输出功率 Pout set / 设定效率 ηset - Pout set；设定效率 ηset = 满载效率 ηfull load × 效率系数 fη。','Thermal calculation: Tamb = Tcase - Tover; Tover = Rth × Pdiss; Pdiss = Pout set / ηset - Pout set; ηset = ηfull load × fη.'),
('变量说明：Tcase 为底板温度 [°C]；Tover 为温升 [°C]；Tamb 为环境温度 [°C]；Pout nom. 为额定输出功率 [W]；Pout set 为设定输出功率 [W]；Pdiss 为内部损耗 [W]；Rth 为热阻 [K/W]；ηset 为设定效率 [%]；ηfull load 为满载效率 [%]；fη 为效率系数。','Tcase = baseplate temperature [°C]; Tover = temperature losses [°C]; Tamb = ambient temperature [°C]; Pout nom. = nominal output power [W]; Pout set = output power set [W]; Pdiss = internal losses [W]; Rth = thermal impedance [K/W]; ηset = efficiency set [%]; ηfull load = efficiency at full load [%]; fη = efficiency factor.'),
('实例：REM6-1212D、输入电压 12 V、负载 50% 时，最大工作环境温度是多少？Tcase = 105°C；额定输出功率 6 W；设定输出功率 6 × 0.5 = 3 W；Rth = 18 K/W；满载效率 89%（查表）；效率系数 0.96（查图）；设定效率 89 × 0.96 = 85.44%；损耗 3 / 0.854 - 3 = 0.51 W；温升 18 × 0.51 = 9.2°C；最大环境温度 105 - 9.2 = 95.8°C。','Practical example: REM6-1212D, 12 V input, 50% load: maximum ambient operating temperature? Tcase = 105°C; nominal output 6 W; output set 6 × 0.5 = 3 W; Rth = 18 K/W; full-load efficiency 89% (table); efficiency factor 0.96 (graph); efficiency set 89 × 0.96 = 85.44%; losses 3 / 0.854 - 3 = 0.51 W; temperature rise 18 × 0.51 = 9.2°C; Tamb = 105 - 9.2 = 95.8°C.'),
('原图横轴为负载 [%]，纵轴为效率系数；效率交叉表为满载效率 [%]，列为输入电压，行为输出电压。','The graph plots efficiency factor against load [%]; the efficiency cross-table gives full-load efficiency [%] by input voltage and output voltage.')
],
[
('其他认证：医疗电气设备第 1-2 部分，基本安全和基本性能通用要求的并列标准：电磁兼容性要求和试验；工业、科学和医疗设备射频骚扰特性限值与测量方法。标准版本及 A、B 类等级见原表。','Other certifications: medical electrical equipment Part 1-2, collateral standard for electromagnetic compatibility requirements and tests; industrial, scientific and medical equipment radio-frequency disturbance characteristics, limits and measurement methods. Standard editions and Class A/B are in the original table.'),
('电磁兼容性测试：静电放电抗扰度，空气 ±15 kV、接触 ±8 kV；射频电磁场辐射抗扰度，10 V/m（80–2500 MHz）、27 V/m（385 MHz）、28 V/m（450 MHz）；电快速瞬变脉冲群抗扰度，DC 端口 ±2 kV；浪涌抗扰度，DC 端口 ±2 kV；射频场感应的传导骚扰抗扰度 6 Vr.m.s；工频磁场 30 A/m。标准编号详见原表。','EMC tests: ESD immunity, air ±15 kV, contact ±8 kV; radiated RF field immunity, 10 V/m (80–2500 MHz), 27 V/m (385 MHz), 28 V/m (450 MHz); fast transient/burst immunity, DC port ±2 kV; surge immunity, DC port ±2 kV; conducted RF disturbance immunity 6 Vr.m.s; power frequency magnetic field 30 A/m. See original table for standard numbers.'),
('尺寸及物理特性：外壳材料为非导电黑色塑料（UL94-V2）；PCB 为 FR4（UL94-V1）；灌封材料为硅胶（UL94-V0）；尺寸（长 × 宽 × 高）31.80 × 20.30 × 10.40 mm；重量 14 g。','Dimension and physical characteristics: case non-conductive black plastic (UL94-V2); PCB FR4 (UL94-V1); potting silicone (UL94-V0); dimensions (L × W × H) 31.80 × 20.30 × 10.40 mm; weight 14 g.'),
('注 6：如需满足 EN 61000-4-4 和/或 EN 61000-4-5，必须使用外部输入滤波电容。推荐元件：5 Vin 使用日本化学 KY 系列 1000 µF/25 V 铝电容，并联 Vishay V10P45 反向二极管；12 Vin 和 24 Vin 使用 KY 系列 470 µF/50 V 铝电容；48 Vin 使用 KY 系列 330 µF/100 V 铝电容。','Note 6: An external input filter capacitor is required to meet EN 61000-4-4 and/or EN 61000-4-5. Recommended: 5 Vin, Nippon Chemi-Con KY series 1000 µF/25 V aluminum capacitor and Vishay V10P45 reverse diode connected in parallel; 12 Vin and 24 Vin, KY series 470 µF/50 V; 48 Vin, KY series 330 µF/100 V.'),
('注 7：整个 REM6 系列无需外部滤波器即可满足 EMI A 类；满足 B 类则需要外部元件。注 8：元件值可根据客户应用进行调整。B 类 EMC 滤波建议的 C1、C2 和 L1 参数及连接方式见原表和电路图；MLCC 为多层陶瓷电容，CMC 为共模扼流圈。','Note 7: The whole REM6 series meets EMI Class A without an external filter and Class B only with external components. Note 8: Component values can be adapted to the customer application. See the original table and circuit for Class B EMC filter C1, C2 and L1 values and connections; MLCC means multilayer ceramic capacitor, CMC means common-mode choke.')
],
[
('尺寸图单位为 mm；A 引脚排列为标准型，C 为另一种排列。图中 Top View 为顶视图，Bottom View 为底视图，embossed logo 为凸印标志，clearance 为电气间隙，restricted area 为限制区域，recommended footprint details 为推荐焊盘图。所有尺寸及公差保留在原图。','Dimension drawing in mm; A pinning is standard and C is the alternative. Top View, Bottom View, embossed logo, clearance, restricted area and recommended footprint details are shown in the original drawings. All dimensions and tolerances are retained.'),
('引脚连接表：Pin # 为引脚号，Single 为单路，Dual 为双路；NC 表示未连接，No Pin 表示无引脚，Com 为公共端。A 排列中若未选择 CTRL 选项，则无 1 号引脚。公差：xx.x = ±0.5 mm，xx.xx = ±0.25 mm。各引脚功能请参阅原文表格。','Pin connections: Pin #, Single and Dual; NC means not connected, No Pin means no pin, and Com means common. For A pinning, pin 1 is absent if CTRL is not selected. Tolerance: xx.x = ±0.5 mm; xx.xx = ±0.25 mm. See original tables for each pin function.'),
('限制区域说明：为满足 IEC 60601-1 的 2 MOPP 要求，初级和次级电路之间至少需要 8 mm 电气间隙和爬电距离。如要求 2 MOPP，该区域内不得布置铜走线和/或元器件。','A minimum of 8 mm clearance and creepage is required between primary and secondary circuit to meet 2 MOPP under IEC 60601-1. No copper traces and/or components are allowed in this area if 2 MOPP is required.')
],
[
('包装信息：管装尺寸（长 × 宽 × 高）255 × 21.8 × 16.5 mm；每管 7 件；储存温度范围 -55°C 至 +125°C；储存湿度最大 5% 至 95% RH，非凝露。包装管尺寸图单位为 mm，具体尺寸及公差见原图。','Packaging information: tube dimensions (L × W × H) 255 × 21.8 × 16.5 mm; quantity 7 pieces; storage temperature -55°C to +125°C; storage humidity 5% to 95% RH maximum, non-condensing. Tube drawing dimensions in mm; see original drawing for dimensions and tolerances.'),
('产品信息和规格可能变更，恕不另行书面通知。产品为多种应用设计，其适用性由每位客户自行负责。未经 RECOM 明确书面同意，不得将产品用于安全关键应用。安全关键应用是指故障可合理预见地危及或导致生命损失、人身伤害或财产损失的应用。对于未经授权将 RECOM 产品用于此类安全关键应用而产生的任何损害索赔，申请方应赔偿并使 RECOM、其关联公司及代表免受损失。','The product information and specifications may be subject to changes even without prior written notice. The product has been designed for various applications; its suitability lies in the responsibility of each customer. The products are not authorized for use in safety-critical applications without RECOM’s explicit written consent. A safety-critical application is an application where a failure may reasonably be expected to endanger or cause loss of life, inflict bodily harm or damage property. The applicant shall indemnify and hold harmless RECOM, its affiliated companies and its representatives against any damage claims in connection with the unauthorized use of RECOM products in such safety-critical applications.')
]]

def footer(canvas,doc):
    canvas.setFont('ZH',8); canvas.setFillColor(colors.grey); canvas.drawRightString(A4[0]-40,25,f'REM6 | {doc.page}')
writer=PdfWriter(); original=PdfReader(str(src))
for i,pairs in enumerate(pages):
    file=tmp/f'translation_{i+1}.pdf'
    doc=SimpleDocTemplate(str(file),pagesize=A4,rightMargin=42,leftMargin=42,topMargin=38,bottomMargin=38)
    story=[Paragraph(f'REM6 数据手册 · 原文第 {i+1} 页译稿',heading),Paragraph('工作稿：文字说明采用中英对照；部分表格仅译列名或参数名。其后附原文页面，保留原始表格与图形。',notes)]
    for z,e in pairs:
        story += [Paragraph(escape(z.replace('µ','μ').replace('³','^3')),cn),Paragraph(escape(e),en)]
    doc.build(story,onFirstPage=footer,onLaterPages=footer)
    for p in PdfReader(str(file)).pages: writer.add_page(p)
    writer.add_page(original.pages[i])
with out.open('wb') as f: writer.write(f)
print(out, len(writer.pages))


