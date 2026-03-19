# Bash-Utilities-Cat-Grep
A custom implementation of basic Unix utilities (cat and grep) written in C (C11 standard).
This project replicates core functionality of standard Linux commands with support for common flags.

🚀 Features
🐱 cat

Read and display file contents

Supported flags:

-b — number non-empty lines

-n — number all lines

-s — squeeze multiple empty lines

-e — show $ at end of lines

-t — display tabs as ^I

-v — show non-printable characters

🔍 grep

Search text using regular expressions

Supported flags:

-e — pattern

-i — ignore case

-v — invert match

-c — count matches

-l — print file names only

-n — show line numbers

---

⚙️ Build & Run
Compile
make cat
make grep

---

#### Run examples
./cat -n file.txt
./grep -i hello file.txt

---

🧪 Testing

You can compare your implementation with standard Linux tools:

cat file.txt
./cat file.txt

grep "text" file.txt
./grep "text" file.txt

---

📌 Goals of the Project

Practice structured programming in C

Learn file handling

Work with command-line arguments

Understand regular expressions (regex)

Replicate real Unix tools behavior

---

### 👨‍💻 Author
**Ilxom**


### 📜 License
This project is open-source and available under the MIT License.