# Fork + Exec Example in C

This program demonstrates how to use `fork()`, `exec()`, and `wait()` system calls in C on a Unix-like operating system (e.g., Ubuntu).  
The child process replaces its image with the `ls -al` command using `execl()`, while the parent process waits for the child to finish and reports its exit status.

---

## 📦 Requirements
- GCC compiler  
- Ubuntu (or any Linux distribution with `gcc` installed)

Install GCC on Ubuntu if missing:
```bash
sudo apt update
sudo apt install build-essential -y
