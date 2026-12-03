# student-note-organizer

Student note organizer project for Data Structures Class

Authors: Tyler Vovan, Arron Shen, Dmytro Vorobiov

## Build and run

```sh
make        # Show available commands (also make help)
make all    # Build the organizer
make run    # Build and start the organizer
make clean  # Remove the Make-built executable
```

### Install Make

The project uses GNU Make and a C++17 compiler. If you need to install them, follow the instructions for your system.

- **macOS.** Run `xcode-select --install` in Terminal. [Apple Command Line Tools instructions](https://developer.apple.com/documentation/xcode/installing-the-command-line-tools)
- **Ubuntu.** Run `sudo apt update` and then `sudo apt install build-essential`. [Ubuntu compiler installation instructions](https://help.ubuntu.com/community/InstallingCompilers#Installing_the_GNU_C_compiler_and_GNU_C.2B-.2B-_compiler)
- **Windows.** Install MSYS2 and open its **UCRT64** terminal. Run `pacman -S --needed make mingw-w64-ucrt-x86_64-gcc`, then run the Make commands above in that terminal. [MSYS2 setup](https://www.msys2.org/) · [GNU Make package](https://packages.msys2.org/packages/make)
- **Windows with WSL.** If you already use Ubuntu in WSL, follow the Ubuntu steps above. [Microsoft WSL setup](https://learn.microsoft.com/en-us/windows/wsl/install)
