
import subprocess
import struct
import sys

input_file = sys.argv[1]
output_file = sys.argv[2]

# Get dimensions
result = subprocess.run(
    ["magick", "identify", "-format", "%w %h", input_file],
    capture_output=True, text=True
)

width, height = map(int, result.stdout.split())

# Get raw RGBA data
result = subprocess.run(
    ["magick", input_file, "-alpha", "on", "-type", "TrueColorAlpha",
     "-depth", "8", "RGBA:-"],
    capture_output=True
)

# Create header and write file
header = b"mcol" + struct.pack("<HH", width, height)

with open(output_file, "wb") as f:
    f.write(header)
    f.write(result.stdout)

print(f"Created {output_file} ({width}x{height})")
