# Chapter 2 · Practical Lab 3 · Evidence
## Enemy wave memory console

Name or student identifier: C00319206[complete]

Date (YYYY-MM-DD): 2026-12-09[complete]

Repository URL, if used: [complete / not used]

Visual Studio version: 2026 [complete]

Platform Toolset: v145 · Language: C++17 · Configuration: Debug · Platform: x64

---

## How to use this evidence record

Complete this file **while you work through the practical**.

Keep answers short. The practical already supplies the required behaviour and expected output, so you do not need to invent a second test suite or run unsafe memory experiments.

When you make a prediction, write it down before running the code. If the result differs, correct the code or your explanation and continue.

Never deliberately run a double delete, use-after-delete, out-of-bounds access or mismatched `delete`/`delete[]`.

---

## 01 · Project setup

**Project name:**
EnemyMemoryWaveLab
[complete]

**Files created:**

- [ ] `Main.cpp`
- [ ] `Enemy.h`
- [ ] `Enemy.cpp`
- [ ] `EnemyWave.h`
- [ ] `EnemyWave.cpp`

**Build settings checked:**

- [ ] Platform Toolset `v145`
- [ ] C++ Language Standard `ISO C++17`
- [ ] Warning Level `/W4`
- [ ] `Debug`
- [ ] `x64`

**First successful output:**

```text
Enemy wave memory lab
```

**Did the empty project build and run successfully?**

[yes]

If no, briefly record the problem you fixed:

[complete]

---

## 02 · One dynamic Enemy

For the single-enemy stage, identify the object and the pointer separately.

**Allocation expression used:**

```cpp
Enemy* pEnemy{ new Enemy()};
```

**Starting health predicted:**
100
[complete]

**Health after 30 damage predicted:**
70
[complete]

**Actual output:**

```text
starting health is: 100
Health after hit is: 70
```

**Who owns the dynamically allocated Enemy?**
Enemy
[one sentence]

**Which statement releases that allocation?**

```cpp
delete pEnemy;
```

**Why does setting the pointer to `nullptr` not replace the required release?**
old adresses
[one sentence]

---

## 03 · Raw dynamic Enemy array

The raw-array experiment uses three Enemy objects in one array allocation.

**Array count:**

[complete]

**Prediction before running:**

- Enemy 0 health: 75[complete]
- Enemy 1 health: 0[complete]
- Enemy 2 health: 40[complete]
- Alive enemies: 2[complete]
- Total health: 115[complete]

**Actual output:**

```text
Enemy wave memory lab

starting health is: 100
Health after hit is: 70
Enemy 0 health: 75
Enemy 1 health: 0
Enemy 2 health: 40
total living enemies: 2
total health: 115
```

**Which cleanup form did you use?**
new Enemy[3];
[complete]

**Why would deleting each element individually be incorrect for this array?**
they are all in one allocation
[one or two sentences]

### Objects versus pointer slots

Complete the statements.

`new Enemy[3]` creates three enemy objects in one array allocation.

`new Enemy*[3]{}` creates three enemy pointer slots and creates zero Enemy objects.

---

## 04 · EnemyWave ownership

`EnemyWave` stores an `Enemy*` member and owns the array that pointer identifies.

**Accepted wave-count range:**
0-5
[complete]

**What happens for `EnemyWave{8}`?**
nullptr
[one sentence]

**Why is this forward declaration sufficient in `EnemyWave.h`?**

```cpp
class Enemy;
```
Because it is creating an object with it.
[one sentence]

**Why must `EnemyWave.cpp` include `Enemy.h`?**
Because it is using a member of Enemy.h
[one sentence]

**Which allocation is owned by the EnemyWave destructor?**
array
[one sentence]

**Which cleanup form must the destructor use?**
delete[]
[complete]

**Why are the copy constructor and copy assignment deleted?**
to prevent enemywave from receiving a shallow copy
[one or two sentences]

---

## 05 · EnemyWave behaviour

For:

```cpp
EnemyWave wave{3};

wave.damageEnemy(0, 25);
wave.damageEnemy(1, 100);
wave.damageEnemy(2, 60);
```

**Prediction before running:**

- `count()`: 3[complete]
- `healthAt(0)`: 75[complete]
- `healthAt(1)`: 0[complete]
- `healthAt(2)`: 40[complete]
- `aliveCount()`: 2[complete]
- `totalHealth()`: 115[complete]

**Actual output:**

```text
Owned Wave
Enemies: 3
Enemy 0 health: 75
Enemy 1 health: 0
Enemy 2 health: 40
Alive enemies: 2
Total health: 115
```

### Invalid index check

For:

```cpp
wave.damageEnemy(9, 10);
```

**Predicted return value:**
count = 0, enemies = nullptr
[complete]

**Did the stored health values remain unchanged?**

[yes]

**Why must the index be checked before `m_enemies[t_index]` is used?**
So there isn't a continuous loop or invalid data
[one sentence]

---

## 06 · Invalid wave

**Prediction for `EnemyWave invalid{8}`:**

- count: 0[complete]
- total health: 0[complete]
- dynamic Enemy array allocated? [no]

**Actual output:**

```text
Invalid Wave
Enemies: 0
Total health: 0
```

---

## Allocation ledger

Record the three ownership cases used in the practical.

| Allocation | What exists | Owner | Matching release |
|---|---|---|---|
| `new Enemy{}` | new enemy object | Enemy | delete, Enemy = nullptr |
| `new Enemy[enemyCount]` | an enemy array with enemyCount as the amount | Enemy | [delete[]] |
| `new Enemy[m_count]` inside `EnemyWave` | an enemy array using m_count as the amount in enemywave | EnemyWave | [delete[]] |

---

## Final console check

Paste your final program output.

```text
Enemy wave memory lab

starting health is: 100
Health after hit is: 70
Enemy 0 health: 75
Enemy 1 health: 0
Enemy 2 health: 40
total living enemies: 2
total health: 115

Owned Wave
Enemies: 3
Enemy 0 health: 75
Enemy 1 health: 0
Enemy 2 health: 40
Alive enemies: 2
Total health: 115

Invalid Wave
Enemies: 0
Total health: 0
```

**Does it match the published output in the practical?**

[yes]

If no, record the remaining difference:

[not applicable]

---

## Short understanding check

Answer each in one or two sentences.

**1. What is the difference between a pointer variable and the dynamically allocated object it identifies?**
a pointer points to the location of a variable, while dynamic allocation uses the storage to initialise an object or array.
[complete]

**2. Why does `new Enemy[3]` use `delete[]` rather than `delete`?**
To delete all parts of the array
[complete]

**3. Why does destroying an `EnemyWave` need to release its array?**
Because it's an array of objects, and each object needs to be deleted.
[complete]

**4. Why does the raw pointer type alone not prove who owns the target?**
It doesn't tell you what class it is from.
[complete]

**5. Why is a correct printed value not enough to prove that the lifetime logic is correct?**
The pointer and target have separate lifetimes.
[complete]

---

## One problem I fixed

Complete this only if you encountered a genuine problem.

**What went wrong?**

[complete / no problem recorded]

**What did I change?**

[complete / not applicable]

**What happened after rebuilding?**

[complete / not applicable]

Do not invent an error if you did not encounter one.

---

## Optional stretch · `empty()`

Complete only if attempted.

**Did you add `bool empty() const;`?**

[yes / no / not attempted]

**Expected results:**

- `EnemyWave{0}` -> `true`
- `EnemyWave{8}` -> `true`
- `EnemyWave{3}` -> `false`

**Actual results:**

[complete / not attempted]

---

## Final checklist

- [ ] I created the Visual Studio solution and project from scratch.
- [ ] All five source/header files are included in the project.
- [ ] The project builds using v145, C++17, `/W4`, Debug and x64.
- [ ] The single dynamic Enemy is released with `delete`.
- [ ] The raw Enemy array is released with `delete[]`.
- [ ] `EnemyWave` rejects counts outside 0–5 without allocating.
- [ ] `EnemyWave` owns one dynamic Enemy array when its count is positive.
- [ ] `EnemyWave::~EnemyWave()` releases that array using `delete[]`.
- [ ] Every array index is validated before use.
- [ ] Copy construction and copy assignment remain disabled.
- [ ] Temporary boundary-check code has been removed.
- [ ] The final console output matches the practical.
- [ ] The final project builds successfully.

---

## Final note

One ownership or lifetime rule I can now explain without copying the workbook:
a pointer and target have separate lifetimes.
[complete]
