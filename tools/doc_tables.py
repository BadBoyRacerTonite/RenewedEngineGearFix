"""Writes the tables of docs/ENGINES.md and docs/EXHAUSTS.md from the packs. Only what is between the lines
<!-- table: ... --> and <!-- end --> changes.

usage: python tools/doc_tables.py
"""
import json
import math
import os
import re

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")


def read(pack, name):
    with open(os.path.join(ROOT, "data", pack, name + ".json"), encoding="utf-8") as f:
        return json.load(f)


def engines(pack):
    rows = ["| Engine | What it is | Fuel | Idle | Redline | Cars |", "|---|---|---|---|---|---|"]
    for id_, e in read(pack, "engines").items():
        if id_[0] == "_":
            continue
        a, name = e["acoustics"], re.sub(r" \((original|written).*", "", e["name"])
        if not name[0].isdigit():  # its size is not in its name
            litres = e["cylinders"] * math.pi / 4 * a["bore"] ** 2 * a["stroke"] / 1e6
            name += f", {litres * 1000:.0f} cc" if litres < 0.95 else f", {litres:.1f} L"
        fuel = "diesel" if e.get("engineType") == "diesel" else "petrol"
        rows.append(f"| `{id_}` | {name} | {fuel} | {e['idleRpm']} | {e['redlineRpm']} | {e['_cars']} |")
    return rows


def exhausts(pack):
    lines, sheet, cars = read(pack, "exhausts"), read(pack, "engines"), {}
    for car, v in read(pack, "vehicles")["vehicles"].items():
        if v["engine"] in sheet:
            cars.setdefault(v.get("exhaust") or sheet[v["engine"]]["stockExhaust"], []).append(car)
    rows = ["| Line | What it is | Cars |", "|---|---|---|"]
    for id_, x in lines.items():
        if id_ in cars:
            name = re.sub(r"^Stock[^:]*: ", "", x["name"])
            rows.append(f"| `{id_}` | {name[0].upper() + name[1:]} | {', '.join(cars[id_])} |")
    return rows


for doc, make in (("ENGINES", engines), ("EXHAUSTS", exhausts)):
    path = os.path.join(ROOT, "docs", doc + ".md")
    with open(path, encoding="utf-8") as f:
        text = f.read()
    text, n = re.subn(r"(<!-- table: (\w+) -->\n).*?(<!-- end -->)",
                      lambda m: m[1] + "\n" + "\n".join(make(m[2])) + "\n\n" + m[3], text, flags=re.S)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print(doc, n, "tables")
