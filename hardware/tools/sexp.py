"""Leitor/escritor mínimo de S-expressions do KiCad."""
import re

_TOK = re.compile(r'\s*(\(|\)|"(?:\\.|[^"\\])*"|[^\s()"]+)')


class Q(str):
    """Texto que deve sair entre aspas."""


def parse(txt):
    pos, stack, cur = 0, [], []
    while True:
        m = _TOK.match(txt, pos)
        if not m:
            break
        pos = m.end()
        t = m.group(1)
        if t == "(":
            stack.append(cur)
            cur = []
        elif t == ")":
            done = cur
            cur = stack.pop()
            cur.append(done)
        elif t.startswith('"'):
            cur.append(Q(t[1:-1].replace('\\"', '"').replace("\\\\", "\\")))
        else:
            cur.append(t)
    return cur


def dump(e, ind=0):
    if isinstance(e, list):
        simples = all(not isinstance(x, list) for x in e)
        if simples:
            return "(" + " ".join(dump(x) for x in e) + ")"
        out = "(" + " ".join(dump(x) for x in e if not isinstance(x, list))
        for x in e:
            if isinstance(x, list):
                out += "\n" + "  " * (ind + 1) + dump(x, ind + 1)
        return out + ")"
    if isinstance(e, Q):
        return '"' + e.replace("\\", "\\\\").replace('"', '\\"') + '"'
    if isinstance(e, float):
        return f"{e:.4f}".rstrip("0").rstrip(".")
    return str(e)


def achar(e, nome):
    return [x for x in e if isinstance(x, list) and x and x[0] == nome]


def um(e, nome):
    r = achar(e, nome)
    return r[0] if r else None
