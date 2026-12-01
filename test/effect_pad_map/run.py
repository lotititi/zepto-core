from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory() as directory:
    for name, definitions in [
        ("default", []),
        ("zeptocore", [
            "-DINCLUDE_ZEPTOCORE=1",
            "-DZEPTOCORE_REMOVE_FX_EXPAND=1",
            "-DZEPTOCORE_REMOVE_FX_SCRATCH=1",
            "-DZEPTOCORE_REMOVE_FX_FILTER=1",
            "-DZEPTOCORE_REMOVE_FX_REPITCH=1",
        ]),
    ]:
        exe = str(Path(directory) / f"effect-pad-map-{name}")
        subprocess.run([
            "cc", "-std=c11", "-O1", "-g", "-Wall", "-Wextra", "-Werror",
            "-fsanitize=address,undefined", "-Ilib", *definitions,
            "test/effect_pad_map/test_effect_pad_map.c", "-o", exe,
        ], cwd=root, check=True)
        subprocess.run([exe], cwd=root, check=True)
