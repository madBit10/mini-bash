📌 Overview

This project is a mini command-line shell implemented in C, designed to replicate core functionalities of the Unix Bash shell. It supports command parsing, input/output redirection, and process execution using Linux system calls.

🔑 Features

Command parsing and tokenization

Input (<), output (>), and append (>>) redirection

Process execution with fork(), exec(), and wait()

Basic error handling for invalid commands or arguments

Modular design for easy extension

⚙️ Technologies Used

Language: C

System Calls: fork(), exec(), wait(), dup2()

Environment: Linux/Unix


🚀 Installation & Compilation

Clone the repository and compile the project:

```
git clone https://github.com/madBit10/mini-bash.git
cd mini-bash
gcc -o bash bash.c
```


▶️ Usage

Run the shell:

```
./bash
```

Example commands

```
ls -l
cat input.txt > output.txt
sort < input.txt >> sorted.txt
```

📂 Project Structure

```
bash-shell/
├── mbash25_Vrushank_Rawal_110192097.c   # Main shell implementation
├── README.md                            # Project documentation
```

