
# Simple Line Editor - Help Guide

## Introduction
This is a command-line text editor developed
using the C programming language.

It allows users to create, view, modify,
search and save text documents.

## Available Commands

### 1. Insert Line
Adds a new line at the specified position.

Example:
- Enter choice: 1
- Enter line number: 1
- Enter text: Hello World

### 2. Delete Line
Deletes a line using its line number.

Example:
- Enter choice: 2
- Enter line number: 1

### 3. Display Document
Displays all stored lines with line numbers.

Example:
- Enter choice: 3

### 4. Save File
Saves the document into document.txt.

Example:
- Enter choice: 4

### 5. Load File
Loads the saved document.

Example:
- Enter choice: 5

### 6. Search Word
Searches for a word in the document.

Example:
- Enter choice: 6
- Enter word to search: Hello

### 7. Count Lines and Words
Displays total lines and words.

Example:
- Enter choice: 7

### 8. Exit
Closes the editor.

Example:
- Enter choice: 8

## Compilation
gcc main.c -o editor

## Execution
.\editor.exe
