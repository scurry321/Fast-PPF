import re

# Read the original file
with open('include/PPF/PPF.cpp', 'r') as f:
    content = f.read()

# Replace getchar calls
content = re.sub(r'(\s*)std::getchar\(\);', r'\1if (!no_gui_mode) std::getchar();', content)

# Replace viewer method calls - but we need to be more careful with syntax
lines = content.split('\n')
new_lines = []

for line in lines:
    if 'customViewer.viewer->' in line:
        indent = len(line) - len(line.lstrip())
        spaces = ' ' * indent
        new_lines.append(f'{spaces}if (!no_gui_mode) {line.strip()}')
    else:
        new_lines.append(line)

content = '\n'.join(new_lines)

# Write the modified file
with open('include/PPF/PPF.cpp', 'w') as f:
    f.write(content)

print("PPF.cpp has been modified for no-GUI mode")
