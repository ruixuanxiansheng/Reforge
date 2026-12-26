"""Regenerate the standalone SVG in the README with Python's standard library."""
from html import escape
from balance import ROOT, read_scoring, score


def render():
    reach, near, facing = read_scoring()
    d_side, angle = 40, 60
    y_ref = score(d_side, angle, reach, near, facing)
    d_front = reach * (1 - (y_ref - facing) / near)
    if not (0 < d_side < reach and 0 < d_front < reach):
        raise ValueError("The example no longer fits this range. Choose another pair.")
    x = lambda d: round(80 + 528 * d / reach, 2)
    y = lambda n: round(350 - n * 260, 2)
    s = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 950 432" role="img">',
         '<title>Reforge 交互物评分曲线</title>',
         '<desc>侧前方 60 度与正前方两个候选物在不同距离下的分数对照。</desc>',
         '<rect width="950" height="432" fill="#111e29" rx="14"/>',
         '<g font-family="Segoe UI,Microsoft YaHei,Noto Sans CJK SC,sans-serif">']
    def label(x1,y1,t,size=14,color="#a5bfcd",weight=400,anchor="start"):
        s.append(f'<text x="{x1}" y="{y1}" font-size="{size}" font-weight="{weight}" fill="{color}" text-anchor="{anchor}">{escape(t)}</text>')
    def line(x1,y1,x2,y2,color="#2b414f",w=1,dash=""):
        strokes=f' stroke-dasharray="{dash}"' if dash else ''
        s.append(f'<path d="M{x1},{y1} L{x2},{y2}" stroke="{color}" stroke-width="{w}" fill="none"{strokes}/>')
    green,amber,ink="#64dec0","#f3b971","#edf5fa"
    label(35,43,"交互优先级",23,ink,700)
    label(174,42,f"距离权重 {near:.0%}   /   朝向权重 {facing:.0%}",15)
    label(54,77,"得分",13,anchor="end")
    for n in range(6):
        p=n/5
        line(x(0),y(p),x(reach),y(p))
        label(60,y(p)+5,f"{p:.1f}",13,anchor="end")
        label(x(p*reach),375,f"{p*reach:g}",13,anchor="middle")
    line(80,350,608,350,"#618191")
    line(80,90,80,350,"#618191")
    label(345,407,"候选命中点距离（厘米）",14,anchor="middle")
    for theta, color in [(0,green),(60,amber)]:
        line(x(0),y(score(0.00001,theta,reach,near,facing)),x(reach),y(score(reach,theta,reach,near,facing)),color,3.4)
    line(x(d_side),y(y_ref),x(d_front),y(y_ref),ink,1.8,"5 4")
    for d,c in [(d_side,amber),(d_front,green)]:
        line(x(d),y(y_ref)+9,x(d),y(0),c,1.2,"4 6")
        s.append(f'<circle cx="{x(d)}" cy="{y(y_ref)}" r="6.5" fill="{c}" stroke="#111e29" stroke-width="2.4"/>')
    label(x(d_side)-9,y(y_ref)+26,"A",17,amber,700,"end")
    label(x(d_front)+6,y(y_ref)-16,"B",17,green,700)
    line(648,83,648,355,"#36505e")
    label(689,111,"同分时的距离",18,ink,700)
    label(689,151,"A   侧前方 60°",16,amber,600)
    label(689,187,f"{d_side:g} cm",28,ink,700)
    label(689,242,"B   正前方 0°",16,green,600)
    label(689,278,f"{d_front:.1f} cm",28,ink,700)
    line(689,307,904,307)
    label(689,343,f"两者得分均为 {y_ref:g}",16,ink,500)
    s.append("</g></svg>")
    return "\n".join(s)+"\n"


if __name__ == "__main__":
    (ROOT / "Docs" / "interaction.svg").write_bytes(render().encode("utf-8"))
