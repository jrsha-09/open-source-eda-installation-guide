# Verilator Options Reference

This file explains the Verilator options used in this lab, other useful options, and the variations tested on the up counter. Results come from **Verilator 5.020** (Ubuntu apt package). Run `verilator --help` for the full list on your version.

## 1. The main command used in this lab

```bash
verilator --binary -j 0 -Wall -Wno-BLKSEQ up_counter.v up_counter_tb.v --top up_counter_tb --timing --trace --CFLAGS "-std=c++20"
```

| Option | Meaning | Notes |
| :--- | :--- | :--- |
| `verilator` | Compiler executable | Installed by `installfinalv2.sh` |
| `--binary` | Build a runnable executable in one step | Generates the C++ model, a `main()`, and runs the build for you (tested) |
| `-j 0` | Parallel jobs; `0` means use all cores | Applies to Verilation and to the C++ build |
| `-Wall` | Enable all style and lint warnings | Stricter than the default. Warnings are fatal unless `-Wno-fatal` is set |
| `-Wno-BLKSEQ` | Silence the warning about blocking `=` in sequential logic | Must come after `-Wall` (order matters, see section 4) |
| `--top up_counter_tb` | Name of the top module | Use the testbench name, not the design name |
| `--timing` | Support delays (`#5`, `#10`, `#200`) in the testbench | Without it, Verilator errors with `NEEDTIMINGOPT`. Tested |
| `--trace` | Enable VCD waveform output | Required so `$dumpfile`/`$dumpvars` produce a file |
| `--CFLAGS "-std=c++20"` | Extra flags for the C++ compiler | Passed through to g++ |

## 2. Other options worth knowing

Only options marked **tested** were run on this design. The others come from `verilator --help`.

| Option | What it does | Status |
| :--- | :--- | :--- |
| `--lint-only` | Check the code for warnings and errors without building anything | **Tested**: runs `--timing` and `-Wall` and exits 0 with the design as is |
| `--trace-fst` | Write waveforms in FST format (smaller and faster than VCD) | **Tested**, but see section 3: the `$dumpfile` name must change to `.fst` |
| `-Wno-fatal` | Print warnings but do not stop the build | **Tested**: builds with exit 0 and one warning shown |
| `-Wno-lint` | Turn off all lint warnings | Not run |
| `-Wno-style` | Turn off style warnings only (keeps lint) | Not run |
| `--Mdir <dir>` | Put generated files in a folder other than `obj_dir` | **Tested** with `-Mdir objA` |
| `-o <name>` | Name the final executable | **Tested**: `-o sim_c` created `build_c/sim_c` with `--Mdir build_c` |
| `--cc` | Generate C++ only; you build later | **Tested** with `--cc ... --exe --build --main`: produced `objD/Vup_counter_tb` |
| `--exe` / `--main` | Link to a C++ executable / auto-generate `main()` | Used with `--cc` (tested) |
| `--build` | Run make after Verilating | Used with `--cc` (tested) |
| `--x-initial <mode>` | How initial X values are set (`0`, `1`, `unique`) | Not run. See the note in section 5 |
| `--assert` | Enable SystemVerilog assertions | Not run (none in this design) |
| `-I<dir>` | Search folder for `include` files | Not run |
| `-O3` | Faster simulation, slower compile | Not run |
| `--coverage-line` / `--coverage-toggle` | Code and toggle coverage | Not run |
| `--trace-depth <n>` | Limit trace hierarchy depth | Not run |
| `--public-flat-rw` | Make internal signals accessible from C++ | Not run |
| `--sc` | Generate SystemC instead of plain C++ | Not run |

## 3. Waveform format: VCD vs FST

The testbench contains:

```verilog
$dumpfile("up_counter.vcd");
```

The file name is only a name. The **format** is set by the Verilator flag:

| Flag | Output format | File extension to use in `$dumpfile` |
| :--- | :--- | :--- |
| `--trace` (used here) | VCD (text) | `.vcd` |
| `--trace-fst` | FST (binary) | `.fst` |

**Gotcha (tested):** building with `--trace-fst` while the testbench still says `up_counter.vcd` writes binary FST data into a file named `.vcd`. The `file` command reports it as `data` (binary), so the name no longer matches the content. Change `$dumpfile` to `"up_counter.fst"` when using `--trace-fst` (tested: this gives a valid FST file).

## 4. Flag order matters

Flags are read left to right. `-Wall` enables the BLKSEQ warning, so `-Wno-BLKSEQ` must come **after** it:

| Command | Result (tested) |
| :--- | :--- |
| `... -Wall -Wno-BLKSEQ ...` | Builds, exit 0 |
| `... -Wno-BLKSEQ -Wall ...` | Fails, exit 1: `%Warning-BLKSEQ` |

## 5. Fixing the warning at the source (alternatives to `-Wno-BLKSEQ`)

The warning is about this testbench line:

```verilog
always #5 clk = ~clk;
```

Three ways to handle it:

1. **Keep the testbench, silence the warning** (the lab command): `-Wno-BLKSEQ` after `-Wall`.
2. **Keep the warnings, do not fail on them**: add `-Wno-fatal`. Tested: exit 0, warning still printed.
3. **Change the testbench** to a non-blocking assignment: `always #5 clk <= ~clk;`. Tested: builds cleanly with `-Wall` and runs (106 lines containing `Count`).

Note on initial values: the testbench declares `reg clk;` with no initial value. Verilator starts it at 0 by default, so the clock toggles. Icarus Verilog starts it at `x`, and `x` stays `x` under `~`. Tested: in Icarus the clock probe printed `x` at times 6 and 16, so the clock never toggles. For a portable testbench, write `reg clk = 0;`.

## 6. Commands that build but skip the one-step binary

Two ways to get the same executable as `--binary`:

```bash
# Option A: Verilator writes C++ only, then build it yourself
verilator --cc --exe --build --main -Wall -Wno-BLKSEQ up_counter.v up_counter_tb.v --top up_counter_tb --timing --trace -j 0

# Option B: the manual's approach (generate, then run make by hand)
verilator --cc -Wall -Wno-BLKSEQ up_counter.v up_counter_tb.v --top up_counter_tb --timing --trace --exe --main -Mdir obj_dir
make -C obj_dir -f Vup_counter_tb.mk Vup_counter_tb
```

`--binary` is the shortest route. Both options above were run and produced a working `Vup_counter_tb` (Option B's make step succeeded and the run printed `Count = 0100` at time 210). Option A is useful when you want to edit the generated C++ (for example, to write your own `main()`).

## 7. Variations to try on the up counter

Try these one at a time. Each was built and run in a scratch copy; the result column is what was observed.

| Change | How | Observed result (tested) |
| :--- | :--- | :--- |
| Wider counter (8-bit) | In `up_counter.v` change `[3:0]` to `[7:0]` and `4'b0000` to `8'b0`; in the testbench change `[3:0]` to `[7:0]` | Builds with exit 0. At time 210 the count is `00010100` (20 rising edges) |
| Synchronous reset | In `up_counter.v` change `always @(posedge clk or posedge rst)` to `always @(posedge clk)` | Builds with exit 0. Reset is applied only on a clock edge (at time 5), not as soon as `rst` goes high |
| Count down | Replace `count + 1` with `count - 1` | Builds with exit 0. Counts go from `0000` to `1111` (wrap) and then decrease |
| FST waveform | Replace `--trace` with `--trace-fst` and change `$dumpfile` to `"up_counter.fst"` | Builds with exit 0. Produces a 612-byte FST file (`file` reports `data`) that GTKWave can open |
| Lint only | Replace `--binary ... ` with `--lint-only ... --timing` | Exit 0, no executable built |
| Custom executable name | Add `--Mdir build_c -o sim_c` | Executable is `build_c/sim_c`; it runs and prints the same output |

Other variations you can try the same way: a longer run (change `#200` to a larger value in the testbench) gives more `$monitor` lines and a longer waveform.

## 8. Quick checklist

- [ ] `--binary` builds and runs the executable in one step
- [ ] `--timing` is present because the testbench uses `#delay`
- [ ] `--trace` is present so the VCD is written
- [ ] The warning flags are in the right order (`-Wall` then `-Wno-BLKSEQ`)
- [ ] `$dumpfile` extension matches the trace format
- [ ] Run the executable from the folder where you want the VCD
