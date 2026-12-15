import os
import sys

SOURCE_DIR = sys.argv[1]

OUTPUT_FILE = sys.argv[2]

EXTENSIONS = (".cpp", ".hpp")

with open(OUTPUT_FILE, "w", encoding="utf-8") as output:
    for root, dirs, files in os.walk(SOURCE_DIR):
        for filename in sorted(files):
            if filename.lower().endswith(EXTENSIONS):
                filepath = os.path.join(root, filename)

                output.write(f"// {filepath}\n")

                with open(filepath, "r", encoding="utf-8", errors="replace") as source:
                    output.write(source.read())

                output.write("\n\n")

print(f"Combined in {OUTPUT_FILE}")
