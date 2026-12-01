from pathlib import Path
import os
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory() as directory:
    exe = str(Path(directory) / "tunnel-crossfade")
    subprocess.run(
        [
            os.environ.get("CC", "cc"),
            "-std=c11",
            "-O1",
            "-g",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-Ilib",
            "test/tunnel_crossfade/test_tunnel_crossfade.c",
            "-o",
            exe,
        ],
        cwd=root,
        check=True,
    )
    subprocess.run([exe], check=True, timeout=45)
