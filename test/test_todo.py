import subprocess
from pathlib import Path

my_file = Path(__file__).resolve()
my_dir = my_file.parent.parent
todo_path = my_dir / "todo"

#print(my_dir)
#print(todo_path)
#print(todo_path.exists())

subprocess.run(todo_path)