# GDB Debugging Lab: Classroom Manager

Welcome to the debugging lab! You have been given a "Classroom Manager" program that has a few intentional bugs. Your goal is to use `gdb` (the GNU Debugger) to find and understand these issues.

## 1. Setup

First, compile the program using the provided `Makefile`. We use the `-g` flag to include debug symbols and `-O0` to disable optimizations.

```bash
make
```

> [!TIP]
> **Mac Users**: On macOS, `lldb` is the default debugger and works better "out of the box" than `gdb`. The commands below include `lldb` equivalents.

## 2. Scenario A: The Silent Error (NaN)

Bob has no grades. Let's see what happens when we calculate his average.

```bash
./buggy_program
# Inside the program:
Enter action (avg/find/exit): avg
Enter student name: Bob
```

**Observation**: The program prints `Bob's average: nan`. This happens when you divide by zero.

### Debugging with GDB or LLDB

| Action | **GDB** Command | **LLDB** Command (Mac) |
| :--- | :--- | :--- |
| **Start** | `gdb ./buggy_program` | `lldb ./buggy_program` |
| **Breakpoint** | `break calculateAverage` | `breakpoint set -n calculateAverage` |
| **Run** | `run` | `run` |
| **Inspect size**| `print s.grades.size()` | `frame variable s.grades.size()` |

GDB/LLDB will stop at the beginning of `calculateAverage`. You'll see the size is `0`, causing the `nan`.

## 3. Scenario B: The Crash (Segmentation Fault)

Try to find a student who doesn't exist, like "Charlie".

```bash
Enter action (avg/find/exit): find
Enter student name: Charlie
```

**Observation**: The program crashes with a `Segmentation fault`.

### Debugging the Crash

1. Start the debugger and `run`.
2. When it crashes, use the stack trace to find the line:
   - **GDB**: `backtrace` (or `bt`)
   - **LLDB**: `thread backtrace` (or `bt`)
3. Inspect the null pointer:
   - **GDB**: `print s`
   - **LLDB**: `frame variable s`

## 4. Useful Commands Refesher

| Action | GDB | LLDB |
| :--- | :--- | :--- |
| Start Run | `run` | `run` |
| Next Line | `next` | `thread step-over` (or `n`) |
| Step In | `step` | `thread step-in` (or `s`) |
| Continue | `continue` | `continue` (or `c`) |
| Print Var | `print x` | `frame variable x` (or `p x`) |
| Call Stack | `backtrace` | `thread backtrace` (or `bt`) |
| Quit | `quit` | `quit` |
