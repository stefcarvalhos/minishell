This project has been created as part of the 42 curriculum by stda-sil and paarcanj.

# Minishell

## 📋 Description

**minishell** is a 42 School project that challenges you to create a functional shell similar to bash. The project involves command parsing, process execution, redirections, pipes, environment variables, and built-ins. It's one of the most complex projects in the curriculum, combining knowledge of processes, file descriptors, strings, and data structures.

---

## 🎯 Features

### Commands and Execution

- ✅ Command execution with PATH
- ✅ Multiple pipes (`|`)
- ✅ Redirections (`<`, `>`, `>>`)
- ✅ Here-doc (`<<`)
- ✅ Environment variables (`$VAR`)
- ✅ Exit status (`$?`)
- ✅ Single and double quotes (`'` and `"`)
- ✅ Signals (Ctrl-C, Ctrl-D, Ctrl-\\)
- ✅ Built-ins

---

## 🔧 Implemented Built-ins

| Built-in | Description |
|----------|----------------|
| `echo` | Prints text (with `-n` option) |
| `cd` | Changes directory |
| `pwd` | Shows current directory |
| `export` | Sets environment variables |
| `unset` | Removes environment variables |
| `env` | Shows environment variables |
| `exit` | Exits the shell |

---

## 🚀 How to Use

### 1. Clone the repository:
```bash
git clone https://github.com/stefcarvalhos/minishell.git
cd minishell
```

### 2. Compile the project:
```bash
make
```

### 3. Run minishell:
```bash
./minishell
```

### 4. Usage examples:

```bash
minishell$ ls -la
```
```bash
minishell$ ls -l | grep minishell | wc -l
```
```bash
minishell$ echo "Hello" > file.txt
```
```bash
minishell$ cat < file.txt
```
```bash
minishell$ echo $USER
```
```bash
minishell$ echo $?
```
```bash
minishell$ pwd
```
```bash
minishell$ exit
```

---

## 🎓 Concepts Learned

- Processes (fork, execve, wait)
- File descriptors and redirection
- Pipes and inter-process communication
- Parsing and syntax analysis
- Environment variables
- Signals
- Readline library
- Complex memory management
- Linked data structures
