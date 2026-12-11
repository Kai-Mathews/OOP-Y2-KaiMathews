# Chapter 3 · Practical Lab 1 · Evidence
## Combat unit inheritance console

Name or student identifier: Kai Mathews[complete]

Date (YYYY-MM-DD): 2026-10-27[complete]

Repository URL, if used: https://github.com/Kai-Mathews/OOP-Y2-KaiMathews

Visual Studio version: C++17, 2026 [complete]

Platform Toolset: **v145** · Language: **C++17** · Build: **Debug / x64** · Warning level: **/W4**

---

## How to use this record

Write short answers as you work through the practical. Use the **expected console output already printed in the lab**; you do not have to create separate test programs, write `assert` statements, or take a screenshot after every line. A short copied transcript or a text-based account is sufficient.

If a result differs, fix your source code and record the corrected result. Do not claim that an unrun or unsuccessful check passed.

## 01 · Project created from scratch

**Project and solution name:** [complete]

Files present:

- [ ] `Main.cpp`
- [ ] `CombatUnit.h`
- [ ] `CombatUnit.cpp`
- [ ] `Archer.h`
- [ ] `Archer.cpp`

- [ ] I selected v145, ISO C++17, `/W4`, and Debug/x64.
- [ ] The first program built and printed `Combat unit inheritance lab`.

**If the first build needed a repair, what did you fix?**

[no repair required]

## 02 · CombatUnit base

What health did you give the first CombatUnit?
60 [complete]

What did `attackPower()` return? [complete]
nothing

**Predict before running:** what should happen when the inner block ends?
+ CombatUnit
Health: 60
Power: 0
- CombatUnit

**What actually appeared in your console?**
+ CombatUnit
Health: 60
Power: 0
- CombatUnit

**Why is `m_health` private rather than directly editable from `main()`?**
it sets the objects health and doesn't need to be directly changed.
[one sentence]

## 03 · Archer inheritance

**Predict before running:** write the order of the two constructor messages and the two destructor messages.

```text
+ CombatUnit
+ Archer
Health: 60
Power: 0
- Archer
- CombatUnit
```

**Actual order:**

```text
+ CombatUnit
Health: 60
Power: 0
+ CombatUnit
Health: 80
Power: 0
+ Archer
- Archer
- CombatUnit
- CombatUnit
```

**Starting health:** [complete]
60

**Archer attack power:** [complete]
0
**Why must the Archer constructor initialise `CombatUnit{t_health}` before its own body runs?**
because it's from another class
[one or two sentences]

**Can Archer directly access CombatUnit’s private `m_health`? Why?**
no, because it's private
[one sentence]

## 04 · Copy or view?

Before running, predict the five attack results.

| Expression | Prediction | Observed |
|---|---|---|
| `archer.attackPower()` | [complete] | [complete] |
| `baseCopy.attackPower()` | [complete] | [complete] |
| `baseView.attackPower()` | [complete] | [complete] |
| `pBase->attackPower()` | [complete] | [complete] |
| `archer.attackPower()` again | [complete] | [complete] |

**Which declaration makes a new independent base object?**
Archer archer{80, 12};
[complete]

**Which declarations are only views of the original Archer?**
CombatUnit const& baseView{archer};
CombatUnit const* pBase{&archer};
[complete]

**Why does a base reference produce the base attack result even though it still refers to the Archer?**
it is copying it's address, and therefore has the same base attack as it.
[one or two sentences]

**Why does the copied CombatUnit produce a destructor message without printing another parameterised constructor message?**
it used an implicitly generated copy constructer.
[one or two sentences]

## 05 · Known-object conversion

Identify the complete object that `pUnit` points into: [complete]

**Expected base health:** [complete]
75
**Expected recovered Archer attack:** [complete]
9
**Observed values:** [complete]

**What fact makes this particular `static_cast<Archer*>` valid?**
static_cast is justified by the known object, Archer* is a public upcast.
[one sentence]

**Should either pointer be deleted in this lab? Explain briefly.**
no, they are in use.
[one sentence]

## 06 · Access investigation

**Before changing the inheritance keyword, predict which access rule will change.**
it makes all of CombatUnits public member protected.
[one sentence]

**Did you temporarily try `protected` inheritance?** [no]

**If attempted, what did the compiler reject?**

[not attempted]

- [ ] I restored `class Archer : public CombatUnit`.
- [ ] The restored project builds successfully.

## Final console check

- [ ] All four sections match the expected output published in the lab.
- [ ] The program reports attack `12` directly, and `0` through the copied/base views.
- [ ] A known-object cast reports base health `75` and recovered attack `9`.
- [ ] The constructor/destructor messages appear in the expected order.
- [ ] I have removed any temporary build-only faults.

**Remaining difference from the published output, if any:**

[none]

## One problem I fixed (only if applicable)

**What happened?** [no issue encountered]

**What did I change?** [not applicable]

**What happened after rebuilding?** [not applicable]

Please do not invent a fault if none occurred.

## Optional stretch · VeteranArcher

**Attempted?** [no]

**Predicted attack for arrow power 12 and bonus 3:** [not attempted]

**Observed:** [not attempted]

**Why did you write `Archer::attackPower()` inside the third-level function?**

[not attempted]

## Final reflection

In one or two sentences, explain one difference between **inheritance**, **object slicing**, and **viewing an existing derived object through its base type**.

[complete]
