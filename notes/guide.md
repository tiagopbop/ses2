# Screenshot Guide

Commands to run in order to capture the screenshots referenced as placeholder figures in the report. Run each command, screenshot the terminal, and save the file under `report/figures/` with the name indicated. Then replace each `\fbox{...}` placeholder in the corresponding `.tex` file with a proper `\includegraphics`.

---

## Figure 1 — Test output + coverage (`fig:test_output`)

**File:** `report/figures/test_output.png`

```bash
cd /path/to/sesp2/gtest
make
```

Screenshot the full terminal output showing all test names with `[ OK ]`, the `[  PASSED  ] 12 tests.` and `[  PASSED  ] 18 tests.` lines, and the gcov summary at the end:

```
Lines executed:100.00% of 40
Branches executed:100.00% of 44
Taken at least once:100.00% of 44
```

**Replace in:** `report/pages/1-UnitTests.tex` — `\label{fig:test_output}`

---

## Figure 2 — ASAN double-free (`fig:asan_df`)

**File:** `report/figures/asan_df.png`

This requires temporarily reverting the double-free fix in `core.c`. In `pwm_alloc`, add back the second `free(pwm)` after `pwm_error(...)`:

```c
if (pwm->file == NULL) {
    free(pwm);
    perror("strdup");
    pwm_error("Could not allocate memory!");
    free(pwm);          // add this back temporarily
    return PWM_MEMORY_ALLOCATION_ERROR;
}
```

Trigger the error by providing a filename that causes `strdup` to fail (hard to trigger directly; alternatively just add a temporary `pwm->file = NULL; free(pwm->file); free(pwm->file);` test call in `main.c` or observe it with ASAN sanitizer output). The ASAN double-free report appears immediately. Screenshot it, then **revert the fix**.

**Replace in:** `report/pages/2-StaticAnalysis.tex` — `\label{fig:asan_df}`

---

## Figure 3a — ASAN use-after-free (`fig:asan_uaf`)

**File:** `report/figures/asan_uaf.png`

Temporarily revert the `pwm_delete` fix. In `core.c`, change:

```c
pwm_node_t* tmp = node->next;
node->next = tmp->next;
free(tmp);
```

back to:

```c
free(node->next);
node->next = node->next->next;
```

Rebuild and run a session that deletes a user:

```bash
cd /path/to/sesp2
make clean all
echo "init p.txt Qses1920
add alice Hello1.
delete alice
quit" | ./pwm
```

ASAN prints the heap-use-after-free report. Screenshot it, then **revert the fix**.

**Replace in:** `report/pages/2-StaticAnalysis.tex` — `\label{fig:asan_uaf}`

---

## Figure 3 — LeakSanitizer memory leak (`fig:asan_leak`)

**File:** `report/figures/asan_leak.png`

Temporarily revert the `pwm_free` fix. In `core.c`, remove `free(pwm->file);` (line 71). Rebuild and run any session that exits cleanly:

```bash
make clean all
echo "init p.txt Qses1920
save
quit" | ./pwm
```

LeakSanitizer will report the leak at exit. Screenshot the output, then **revert the fix**.

**Replace in:** `report/pages/2-StaticAnalysis.tex` — `\label{fig:asan_leak}`

---

## Figure 4 — Fuzzer crash detection (`fig:fuzzer_run`)

**File:** `report/figures/fuzzer_run.png`

This requires the unfixed `pwm` binary (before the fuzzing fixes). The original buggy binary (`pwm` before fixing `list_command` and the `pwm_open` memory leak) is needed. If you have the original commit, check it out in a separate directory and compile it, then run the fuzzer against it.

Alternatively, temporarily revert the `list_command` fix: move `printf("In memory-contents for '%s'\n", (*pwm)->file)` back to before `assert_state_and_args`. Then:

```bash
make clean all
cd fuzzing
make
./gblab.sh
./gradamsa.sh inputs/blab*.txt
./fuzzpwm.sh inputs/*
```

Screenshot the terminal showing `Possible program crash for inputs/blabX.txt` lines and the final crash count. Then **revert the fix**.

**Replace in:** `report/pages/3-Fuzzing.tex` — `\label{fig:fuzzer_run}`

---

## Figure 5 — MAC tamper detection (`fig:mac_tamper`)

**File:** `report/figures/mac_tamper.png`

```bash
cd /path/to/sesp2
echo "init passfile.txt Qses1920
add alice Hello1.
save
quit" | ./pwm

# Edit the file to simulate tampering
sed -i 's/alice/attacker/' passfile.txt

# Try to open it
echo "open passfile.txt Qses1920
quit" | ./pwm
```

Screenshot the terminal showing the `PWM error! File ... integrity check failed` message.

**Replace in:** `report/pages/4-DesignVulnerabilities.tex` — `\label{fig:mac_tamper}`

---

## Figure 6 — pwm stack-smashing exploit (`fig:exploit_pwm`)

**File:** `report/figures/exploit_pwm.png`

```bash
cd /path/to/sesp2/ss
make clean all
ADDR=$(./nr.sh ./pwm < /dev/null | head -1)
{ python3 sc_xploit_pwm.py sc_x86_64.bin "$ADDR" 288 20;
  echo "quit"; echo "id"; echo "whoami"; } | ./nr.sh ./pwm
```

Screenshot the full terminal from the buffer address line through `uid=1000(loading)...` and `loading`.

**Replace in:** `report/pages/5-StackSmashing.tex` — `\label{fig:exploit_pwm}`

---

## Figure 7 — hello warm-up exploit (`fig:exploit_hello`)

**File:** `report/figures/exploit_hello.png`

```bash
cd /path/to/sesp2/ss
ADDR=$(./nr.sh ./hello < /dev/null | head -1)
{ python3 sc_xploit.py sc_x86_64.bin "$ADDR" 128 20;
  echo "id"; echo "whoami"; } | ./nr.sh ./hello
```

Screenshot the buffer address, the `dump_stack` output (stack layout visible in output), and the final `uid=...` / `loading` lines.

**Replace in:** `report/pages/5-StackSmashing.tex` — `\label{fig:exploit_hello}`

---

## Figure 8 — Format string leak (`fig:format_string_leak`)

**File:** `report/figures/format_string_leak.png`

```bash
cd /path/to/sesp2/ss
echo "help %p.%p.%p.%p.%p.%p
quit" | ./nr.sh ./pwm
```

Screenshot the line showing `>> Command: 'help' [ '0x....(nil).0x....' ]` with the leaked stack addresses.

**Replace in:** `report/pages/5-StackSmashing.tex` — `\label{fig:format_string_leak}`

---

## Replacing a placeholder in LaTeX

Once you have the screenshot saved, open the relevant `.tex` file and replace the placeholder block:

```latex
% BEFORE (placeholder):
\begin{figure}[H]
  \centering
  \fbox{\rule{0pt}{4cm}\rule{0.85\textwidth}{0pt}}
  \caption{...}
  \label{fig:xxx}
\end{figure}

% AFTER (with screenshot):
\begin{figure}[H]
  \centering
  \includegraphics[width=0.85\textwidth]{xxx}
  \caption{...}
  \label{fig:xxx}
\end{figure}
```

The image file goes in `report/figures/xxx.png` and the `\graphicspath{{./figures/}}` in `main.tex` handles the path automatically.
