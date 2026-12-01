# Solegram: converts the Android app icon layers (VectorDrawable XML) into
# one SVG per icon for Solegram Desktop.
#
# Usage: python -I vector_to_svg.py <dir with bg_<name>.xml and fg_<name>.xml> <out dir>
#
# Supports what the Solegram icons use: <path> with pathData, fillColor
# (#RGB, #RRGGBB, #AARRGGBB), fillType, and aapt:attr linear/radial gradients.

import os
import sys
import xml.etree.ElementTree as ET

A = '{http://schemas.android.com/apk/res/android}'


def color(value):
    v = value.strip().lstrip('#')
    if len(v) == 3:
        v = ''.join(c * 2 for c in v)
    if len(v) == 6:
        return '#' + v, 1.0
    if len(v) == 8:
        return '#' + v[2:], int(v[:2], 16) / 255.0
    raise ValueError('bad color ' + value)


def stop(offset, value):
    rgb, alpha = color(value)
    extra = '' if alpha >= 1.0 else f' stop-opacity="{alpha:.3f}"'
    return f'<stop offset="{offset}" stop-color="{rgb}"{extra}/>'


class Writer:
    def __init__(self, prefix):
        self.prefix = prefix
        self.defs = []
        self.body = []
        self.count = 0

    def gradient(self, g):
        self.count += 1
        gid = f'{self.prefix}{self.count}'
        items = g.findall('item')
        stops = [stop(i.get(A + 'offset'), i.get(A + 'color')) for i in items]
        if not stops:
            start = g.get(A + 'startColor')
            end = g.get(A + 'endColor')
            stops = [stop('0', start), stop('1', end)]
        kind = g.get(A + 'type', 'linear')
        if kind == 'linear':
            self.defs.append(
                f'<linearGradient id="{gid}" gradientUnits="userSpaceOnUse" '
                f'x1="{g.get(A + "startX")}" y1="{g.get(A + "startY")}" '
                f'x2="{g.get(A + "endX")}" y2="{g.get(A + "endY")}">'
                + ''.join(stops) + '</linearGradient>')
        elif kind == 'radial':
            self.defs.append(
                f'<radialGradient id="{gid}" gradientUnits="userSpaceOnUse" '
                f'cx="{g.get(A + "centerX")}" cy="{g.get(A + "centerY")}" '
                f'r="{g.get(A + "gradientRadius")}">'
                + ''.join(stops) + '</radialGradient>')
        else:
            raise ValueError('gradient type ' + kind)
        return f'url(#{gid})'

    def layer(self, path):
        root = ET.parse(path).getroot()
        for p in root.iter('path'):
            fill = 'none'
            opacity = ''
            if p.get(A + 'fillColor'):
                rgb, alpha = color(p.get(A + 'fillColor'))
                fill = rgb
                if alpha < 1.0:
                    opacity = f' fill-opacity="{alpha:.3f}"'
            for attr in p.findall('{http://schemas.android.com/aapt}attr'):
                if attr.get('name') == 'android:fillColor':
                    fill = self.gradient(attr.find('gradient'))
            rule = ''
            if p.get(A + 'fillType', '').lower() == 'evenodd':
                rule = ' fill-rule="evenodd"'
            d = p.get(A + 'pathData')
            self.body.append(f'<path d="{d}" fill="{fill}"{opacity}{rule}/>')


def main():
    src, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    names = sorted(f[3:-4] for f in os.listdir(src) if f.startswith('bg_'))
    for name in names:
        w = Writer(name + '_g')
        w.layer(os.path.join(src, f'bg_{name}.xml'))
        w.layer(os.path.join(src, f'fg_{name}.xml'))
        svg = ('<svg xmlns="http://www.w3.org/2000/svg" width="108" '
               'height="108" viewBox="0 0 108 108">'
               + ('<defs>' + ''.join(w.defs) + '</defs>' if w.defs else '')
               + ''.join(w.body) + '</svg>\n')
        with open(os.path.join(out, name + '.svg'), 'w', encoding='utf-8',
                  newline='\n') as f:
            f.write(svg)
        print(name)


if __name__ == '__main__':
    main()
