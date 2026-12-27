"""Rewrites the engines.json and vehicles.json of every pack with one layout: the same fields in the same order, the engines
of a section sorted by cylinders, "_cars" filled in from vehicles.json. Only the layout changes, never a value. An engine
stays in the section ("_8", "_diesel"...) it was written in.

usage: python tools/tidy_data.py [data folder]
"""
import json
import os
import sys

DATA = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data")
WIDTH = 118

# one tuple = one line of the file
ENGINE = [
    ("name",), ("_cars",), ("engineType", "cylinders", "exhaustBanks"),
    ("idleRpm", "redlineRpm", "limiterRpm", "limiterType", "launchRpm"), ("torqueCurve",), ("engineInertia",),
    ("turbo", "turboParallel", "turboSpool", "turboBoost"), ("turboSpec",), ("acoustics",), ("soundTone",), ("voice",), ("detail",),
    ("afterfire",), ("gears", "finalDrive", "wheelRadius"), ("gearbox",), ("transmission",), ("stockExhaust",), ("line",),
]
CAR = [("engine",), ("exhaust",), ("exhaustAt",), ("line",), ("transmission",), ("set",), ("parts",), ("note",)]
ACOUSTICS = [
    ("bore", "stroke", "compression", "valves", "rodRatio"), ("firing", "fireAt"), ("exCam", "inCam", "lobeSeparation"),
    ("caseCompression", "gearDrive"), ("manifold",), ("intake",), ("fan",), ("blower",),
]
MANIFOLD = ["layout", "primary", "primaryLens", "cross", "uppipe", "secondary", "dump"]
INTAKE = ["throttle", "tb", "runner", "plenum", "duct", "airbox", "snorkel", "filter"]
TONE = ["gain", "bright", "roar", "pulse", "noise", "intake", "turbo", "knock", "lope", "idleGain", "idleMap", "closedMap"]


def ordered(obj, keys):
    return {k: obj[k] for k in [k for k in keys if k in obj] + [k for k in obj if k not in keys]}


def wrap(items, indent, first):
    """Items separated by commas, on as many lines as needed; `first`: columns already used on the first line."""
    lines, used = [""], first
    for i, item in enumerate(items):
        text = item + ("," if i < len(items) - 1 else "")
        if lines[-1] and used + 1 + len(text) > WIDTH:
            lines.append("")
            used = indent
        lines[-1] += (" " if lines[-1] else "") + text
        used += len(text) + 1
    return ("\n" + " " * indent).join(lines)


def field(key, value, indent):
    head = json.dumps(key) + ": "
    if key == "acoustics":
        return head + "{\n" + block(value, ACOUSTICS, indent + 2) + "\n" + " " * indent + "}"
    if key in ("manifold", "intake") and isinstance(value, dict):
        value = ordered(value, MANIFOLD if key == "manifold" else INTAKE)
    if key == "soundTone":
        value = ordered(value, TONE)
    text = head + json.dumps(value, ensure_ascii=False)
    if indent + len(text) < WIDTH or not isinstance(value, (dict, list)):
        return text
    column = indent + len(head) + 1
    if isinstance(value, list):
        return head + "[" + wrap([json.dumps(v) for v in value], column, column) + "]"
    return head + "{" + wrap([json.dumps(k) + ": " + json.dumps(v) for k, v in value.items()], column, column) + "}"


def block(obj, rows, indent):
    known = {k for row in rows for k in row}
    out = []
    for row in rows + [(k,) for k in obj if k not in known]:
        parts = [field(k, obj[k], indent) for k in row if k in obj]
        if parts:
            out.append(" " * indent + ", ".join(parts))
    return ",\n".join(out)


def read(*path):
    with open(os.path.join(DATA, *path), encoding="utf-8") as f:
        return json.load(f)


def write(text, *path):
    with open(os.path.join(DATA, *path), "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


for pack in sorted(p for p in os.listdir(DATA) if os.path.isfile(os.path.join(DATA, p, "vehicles.json"))):
    engines, vehicles, cars = read(pack, "engines.json"), read(pack, "vehicles.json"), {}
    for car, v in vehicles["vehicles"].items():
        cars.setdefault(v.get("engine"), []).append(car)

    sections = []  # (key, title, [(id, engine)])
    for id_, e in engines.items():
        if id_[0] != "_":
            sections[-1][2].append((id_, {**e, "_cars": ", ".join(cars.get(id_, []))}))
        elif id_ != "_readme":
            sections.append((id_, e, []))
    text = "{\n  \"_readme\": " + json.dumps(engines["_readme"])
    for key, title, group in sections:
        text += ",\n\n\n  " + json.dumps(key) + ": " + json.dumps(title)
        for id_, e in sorted(group, key=lambda g: g[1]["cylinders"]):
            text += ",\n\n  " + json.dumps(id_) + ": {\n" + block(e, ENGINE, 4) + "\n  }"
    write(text + "\n}\n", pack, "engines.json")

    text = "{\n  \"_readme\": " + json.dumps(vehicles["_readme"]) + ",\n\n  \"parts\": " + json.dumps(vehicles["parts"])
    text += ",\n\n  \"vehicles\": {\n"
    text += ",\n\n".join(f"    {json.dumps(n)}: {{\n{block(v, CAR, 6)}\n    }}" for n, v in vehicles["vehicles"].items())
    write(text + "\n  }\n}\n", pack, "vehicles.json")
    print(pack, sum(len(g) for _, _, g in sections), "engines,", len(vehicles["vehicles"]), "cars")
