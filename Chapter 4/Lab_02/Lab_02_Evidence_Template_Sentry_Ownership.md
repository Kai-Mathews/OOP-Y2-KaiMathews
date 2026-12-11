# Sentry ownership and cache console evidence

**Chapters 4–5 · Practical lab 02**

Name or student identifier: C00319206
Date (YYYY-MM-DD):  2026-12-11
Visual Studio version: 2026
Project or repository location:

Predict before running each relevant stage or reading its expected result. Record actual output and a short explanation. Use the console checks in the lab. Mark checks you could not run and give the reason.

## 01 Set up SmartSentryLab

Project name: SmartSentryLab

- [ ] `Main.cpp`
- [ ] `Bot.h`
- [ ] `Bot.cpp`
- [ ] `Score.h`
- [ ] `Score.cpp`
- [ ] v145, C++17, `/W4`, `/EHsc`, precompiled headers disabled, Debug / x64

Did the first build succeed?  Yes

If you had to fix something, what changed?

Actual first console output:

```text
Sentry ownership lab
```

## 02 Define a bot and trace its lifetime

Predict the three Bot 5 lines that should follow the lab heading.

```text
+ Bot 5
Bot ID: 5
- Bot 5
```

Actual three lines:

```text
+ Bot 5
Bot ID: 5
- Bot 5
```

What triggers the destructor for the local `bot`?  the inner block ending

Did you remove the temporary block before Stage 03? Yes

## 03 Move a unique owner

Predict before running:

- Will `first` be empty after the move? Yes
- Does `second.get()` still give the address saved in `borrowed`? Yes
- What will `squad[0]->id()` report? 7
- Which operation destroys Bot 7? squad.clear()
- How many construction and destruction messages will appear? one

Actual output for `Exclusive ownership`:

```text
Sentry ownership lab

+ Bot 7
still equals borrowed
squad 0 is: 7
- Bot 7
```

| Checkpoint | Which handle owns Bot 7? | Can the borrowed address still be used? |
|---|---|---|
| Factory result assigned to first | | |
| Owner moved into second | | |
| Owner moved into squad | | |
| Vector cleared | | |

^^ This needs to be rephrased or have comments because it makes absolutely 0 sense

Why does the borrowed pointer carry no ownership?  It is only pointing to an adress
Which operation makes its old address unusable, and why? making it equal nullptr, assigning it a value.

## 04 Share a bot with the HUD

Predict the strong owner count after making `hud` and after resetting `world`. Also predict which reset prints the destructor line.
2, 1, hud.reset()

Actual output for `Shared ownership`:

```text
Shared Ownership
+ Bot 20
Owners after HUD: 2
Owners after reset: 1
HUD bot: 20
- Bot 20
```

Why does Bot 20 survive `world.reset()`? What ends its lifetime? it only points to world, it ends when hud.reset() is called.

On paper, what would go wrong if another independent `shared_ptr<Bot>` were constructed from `world.get()`? the shared resources wouldn't be deleted until the final strong owner goes away.

## 05 Observe a partner with a weak pointer

Predict the IDs that Bot 31 reports before and after the last strong owner of Bot 32 resets. Does the weak link keep Bot 32 alive? 32, -1, no.

Actual output for `Weak partner`:

```text
Weak Partner
+ Bot 31
+ Bot 32
 Partner before reset: 32
- Bot 32
 Partner after reset: -1
- Bot 31
```

What does `lock()` return after Bot 32 is destroyed?  -1
On paper, why would two strong partner links keep both bots alive? they can access eachothers data

## 06 Cache a total within one call

Predict the scores and helper calls with weights `{2, 4, 6}` and four samples. First add the weights once. Use that total for each sample to predict the score, then count how many times each version calls the helper.

| Prediction | Repeated version | Cached version |
|---|---|---|
| Final score | | |
| Helper calls | | |

Actual output for `Cache check`:

```text

```

Start with two zeroed counters for each boundary case. Copy the two score and two call lines into the matching row. Restore the four-sample input after the two checks.

| Input | Expected repeated score / calls | Expected cached score / calls | Observed repeated score / calls | Observed cached score / calls | Pass / fail / not run |
|---|---|---|---|---|---|
| `{2, 4, 6}` with 0 samples | 0 / 0 | 0 / 0 | | | |
| Empty weights with 2 samples | 0 / 2 | 0 / 1 | | | |

Why does the saved total stay valid for this call?  
For the four-sample run, copy `Repeated calls` and `Cached calls` from your output. Subtract cached calls from repeated calls. How many helper calls did you avoid for the same score?  
For a possible elapsed-time follow-up, complete both lines. You do not need to run a benchmark for the core lab.

- I would time ___, in milliseconds, with console printing outside the timed section.
- I would use the same weights ___, sample count ___ and number of repetitions ___ for both versions in the same Release build. I would compare the median (middle) time for each version across several runs.

## 07 Verify and save your work

- [ ] The project builds in Debug / x64 with the Stage 01 settings and all five files.
- [ ] I checked the construction and destruction order and the three ownership examples.
- [ ] I used smart-pointer cleanup and never dereferenced an empty owner or an expired borrowed address.
- [ ] Repeated and cached scoring agree in the required cases.
- [ ] The cached version calls the helper exactly once for a positive sample count and zero times otherwise.
- [ ] The final output has the lab heading and four sections in order. The temporary Bot 5 block is gone and the scoring inputs have been restored.
- [ ] I saved the editable solution, project files, source and evidence.

Does the final console output match the lab? No 
Remaining difference, if any: part 6 is not done
One class or ownership idea I can explain in my own words: none

## Optional extension Clone an ability

not attempted:  
Original and clone powers before and after changing only the clone to 15:  
Result of the live-address comparison:  
Where did you call `clone()` through the base interface, and how did the checked cast establish the clone’s derived type?  
Temporary output removed and core transcript rechecked:

## Optional extension Profile the scoring workload

not attempted:  
Build configuration, version of the ProfileProbe candidate and command arguments:  
One profiler function row, CPU value and unit:  
One limitation of the capture or workload:

