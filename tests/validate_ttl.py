from pathlib import Path
import re

ttl = Path("TTArp.ttl").read_text(encoding="utf-8")
assert ttl.count("a atom:AtomPort") == 2
assert ttl.count("a atom:AtomPort, lv2:InputPort") == 1
assert ttl.count("a atom:AtomPort, lv2:OutputPort") == 1
assert len(re.findall(r"a lv2:InputPort, lv2:ControlPort", ttl)) == 32
assert "TTArp.so" in Path("manifest.ttl").read_text(encoding="utf-8")
print("TTL structural checks passed; external LV2 validation still required.")
