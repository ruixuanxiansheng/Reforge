"""Export the native AttributeSet defaults and reproduce two design calculations.

Run from any directory with Python 3.9+. This script reads only Reforge source.
It does not open .uasset packages, start Unreal or change project settings.
"""
import argparse
import csv
import io
import math
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MODULE = ROOT / "Source" / "Reforge"
CSV = ROOT / "Docs" / "attribute-defaults.csv"
SETS = ("Character", "NPC", "Vehicle")
NUMBER = r"-?(?:\d+(?:\.\d*)?|\.\d+)"


def source(side, group, name, suffix):
    return (MODULE / side / group / (name + suffix)).read_text(encoding="utf-8-sig")


def read_defaults():
    """Refuse to silently skip a field if the constructor syntax changes."""
    defaults = {}
    for group in SETS:
        name = "AS_" + group
        header = source("Public", "GAS", name, ".h")
        cpp = source("Private", "GAS", name, ".cpp")
        declared = re.findall(r"^\s*FGameplayAttributeData\s+(\w+)\s*;", header, re.M)
        values = re.findall(r"^\s*Init(\w+)\(\s*(" + NUMBER + r")f?\s*\)\s*;", cpp, re.M)
        if not declared or sorted(declared) != sorted(k for k, _ in values):
            raise ValueError(f"{name}: check declarations and Init calls")
        defaults[group] = {k: float(v) for k, v in values}
    return defaults


def export(defaults):
    buf = io.StringIO()
    writer = csv.writer(buf, lineterminator="\n")
    writer.writerow(("attribute_set", "field", "native_default", "source"))
    for group, attrs in defaults.items():
        for key, value in attrs.items():
            writer.writerow((group, key, f"{value:g}", f"Source/Reforge/Private/GAS/AS_{group}.cpp"))
    return buf.getvalue()


def read_scoring():
    header = source("Public", "Comps", "Comp_Interaction", ".h")
    cpp = source("Private", "Comps", "Comp_Interaction", ".cpp")
    radius = re.search(r"float\s+InteractionRange\s*=\s*(" + NUMBER + r")f?\s*;", header)
    weights = re.search(
        r"Candidate\.Score\s*=\s*DistanceScore\s*\*\s*(" + NUMBER +
        r")f?\s*\+\s*DotProduct\s*\*\s*(" + NUMBER + r")f?\s*;", cpp)
    if not (radius and weights):
        raise ValueError("Review UComp_Interaction::CalculateScore before running this example.")
    return float(radius[1]), float(weights[1]), float(weights[2])


def score(distance_cm, angle_deg, reach, near, facing):
    """Evaluate the score AFTER a candidate has passed the collision query."""
    if distance_cm < 0 or reach <= 0 or not 0 <= angle_deg <= 180:
        raise ValueError("Distances and angle out of range")
    # GetSafeNormal returns the zero vector when the displacement is zero.
    dot = math.cos(math.radians(angle_deg)) if distance_cm > 0 else 0.0
    return near * max(0.0, 1.0 - distance_cm / reach) + facing * dot


def expected_damage(base, chance, multiplier):
    """Analysis only. Assumes a hit and no mitigation."""
    if not 0 <= chance <= 1 or base < 0 or multiplier < 0:
        raise ValueError("Invalid critical-hit parameters")
    return base * ((1.0 - chance) + chance * multiplier)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--write", action="store_true", help="regenerate the tracked CSV")
    action.add_argument("--check", action="store_true", help="fail on stale CSV or a broken example")
    args = parser.parse_args()
    values = read_defaults()
    text = export(values)
    if args.write:
        CSV.parent.mkdir(exist_ok=True)
        CSV.write_bytes(text.encode("utf-8"))
    if args.check and (not CSV.is_file() or CSV.read_text(encoding="utf-8") != text):
        raise SystemExit("CSV differs from the native attributes. Review and run --write.")
    print("Native defaults:", ", ".join(f"{k}={len(v)}" for k, v in values.items()))
    reach, near, facing = read_scoring()
    print(f"Interaction: range={reach:g} cm, distance={near:g}, direction={facing:g}")
    for distance, angle in [(40, 60), (70, 0), (80, 0)]:
        value = score(distance, angle, reach, near, facing)
        print(f"  distance={distance} cm angle={angle} deg -> {value:.3f}")
    npc = values["NPC"]
    for kind in ("MeleeDamage", "RangedDamage"):
        mean = expected_damage(npc[kind], npc["CriticalChance"], npc["CriticalDamage"])
        print(f"  {kind}, expected before mitigation -> {mean:.3f}")
    if args.check:
        for key, maximum in (("HP", "MAXHP"), ("Stamina", "MAXStamina"), ("Load", "MAXLoad")):
            if not 0 <= values["Character"][key] <= values["Character"][maximum]:
                raise SystemExit(f"Character.{key} outside its valid range")
        if not math.isclose(near + facing, 1) or min(near, facing) < 0 or reach <= 0:
            raise SystemExit("Check interaction parameters")
        print("OK: native defaults, CSV and bounds")


if __name__ == "__main__":
    main()
