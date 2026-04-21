# Building PES-VCS — A Version Control System from Scratch

## 📌 Objective
This project implements a simplified version control system inspired by Git.  
It tracks file changes, stores snapshots efficiently using hashing, and supports commit history.

---

## ⚙️ Platform
- Ubuntu 22.04
- GCC Compiler
- OpenSSL (for SHA-256 hashing)

---

## 🚀 Features Implemented

- Repository initialization (`pes init`)
- File staging (`pes add`)
- Commit creation (`pes commit`)
- Commit history (`pes log`)
- Content-addressable storage using SHA-256
- Index (staging area) implementation
- Tree and commit object structure

---

## 🛠️ Build Instructions

```bash
make



./pes init
echo "hello" > file.txt
./pes add file.txt
./pes commit -m "first commit"
./pes log
