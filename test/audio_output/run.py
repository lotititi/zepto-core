from pathlib import Path
import os
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory() as directory:
    exe = str(Path(directory) / "audio-output")
    subprocess.run(
        [
            os.environ.get("CC", "cc"),
            "-std=c11",
            "-O1",
            "-g",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-fsanitize=address,undefined",
            "-Ilib",
            "test/audio_output/test_audio_output.c",
            "-o",
            exe,
        ],
        cwd=root,
        check=True,
    )
    subprocess.run([exe], check=True, timeout=45)
