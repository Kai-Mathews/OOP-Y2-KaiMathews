# Chapter 2 · Practical Lab 2 · Evidence
## Beacon pool console

Name or student identifier: C00319206 [complete]

Date (YYYY-MM-DD): 2026-12-09[complete]

Repository URL, if used: [complete / not used]

Visual Studio version: 2026 [complete]

Platform Toolset: v145 · Language: C++17 · Configuration: Debug · Platform: x64

---

## How to use this evidence record

Complete this file **while you work through the lab**.

Keep answers short. You do not need to invent a separate test suite, use `assert`, or create extra screenshots. The practical already gives you the calls and expected console results needed for the core checks.

When the lab asks for a prediction, write it down before you run the program. If your prediction is wrong, correct the code or your explanation and continue.

---

## 01 · Project setup

**Project name:**
BeaconPoolLab
[complete]

**Files created:**

- [ ] `Main.cpp`
- [ ] `Beacon.h`
- [ ] `Beacon.cpp`
- [ ] `Receiver.h`
- [ ] `Receiver.cpp`
- [ ] `BeaconPool.h`
- [ ] `BeaconPool.cpp`

**Build settings checked:**

- [ ] Platform Toolset `v145`
- [ ] C++ Language Standard `ISO C++17`
- [ ] Warning Level `/W4`
- [ ] `Debug`
- [ ] `x64`

**First successful console output:**

```text
Beacon pool lab
```

**Did the starter project build and run successfully?**

[yes]

If no, briefly record the problem you fixed:

[not applicable]

---

## 02 · Receiver and Beacon

The receiver uses a `Beacon const&` parameter but does not contain a `Beacon` by value.

**Why is this enough in `Receiver.h`?**

```cpp
class Beacon;
```
It supplies the type name.
[one sentence]

**Which files did you include in `Receiver.cpp` before calling `t_beacon.x()`?**
Receiver::Receiver and Receiver::rangeTo
[complete]

**Prediction before running:**

A receiver at 35 and a beacon at 10 should have range: 20 [complete]

**Actual output:**

```text
Beacon pool lab

Connection check
Range to beacon: 25
```

**Status:**

[complete]

---

## 03 · BeaconPool composition

`BeaconPool` contains:

```cpp
public:
	static constexpr int CAPACITY{ 3 };
	BeaconPool() = default;
	int request(int t_strength);
	bool release(int t_index);
	int activeCount() const;
	int strengthAt(int t_index) const;
	static int successfulRequests();
private:
	Beacon m_beacons[CAPACITY];
	static int s_successfulRequests;
```

**Why does `BeaconPool.h` need the complete `Beacon` definition rather than only a forward declaration?**
It needs the full definition since it's using a memeber of the class.
[one or two sentences]

**What does this declaration permit?**

```cpp
friend class BeaconPool;
```
Allows you to use the classes private and protected members
[one sentence]

**Does friendship itself make `BeaconPool` own a `Beacon`?**

No, it is only allowing BeaconPool to use it's members, not own them.

**Status:**

[complete]

---

## 04 · Request logic

For a valid request, the pool should activate the first free slot.

### Published sequence

**My prediction before running:**

- request 30 -> slot 1
- request 60 -> slot 1
- request 90 -> slot 1
- request 50 -> slot 1

**Actual values:**

- Request 30 -> slot 0
- Request 60 -> slot 1
- Request 90 -> slot 2
- Request 50 -> slot -1

**What range of signal strengths does your `request()` accept?**
0 to 100 inclusive
[complete]

**When should `s_successfulRequests` increase?**
after a slot has been activated
[one sentence]

**Status:**

[complete]

---

## 05 · Release and reuse

The core sequence releases the second checkout and then requests a new strength of 75.

**Prediction before running:**

- released slot: 1[complete]
- released result: true[complete]
- strength after release: 0[complete]
- reused slot: [complete]

**Actual result:**

```text
Beacon pool lab

Connection check
Range to beacon: 25

Pool A
Start active: 0

Request 30 -> slot 0
Request 60 -> slot 1
Request 90 -> slot 2
Request 50 -> slot -1
Active beacons: 3
Successful requests: 3

Release and reuse
Released slot 1: true
Strength after release: 0
Request 75 -> slot 1
Active beacons: 3
Successful requests: 4
```

**Why does `reset()` clear the strength as well as the active flag?**
Because it's resets the beacons values
[one sentence]

**Why must `release()` validate the index before accessing the array?**
so it doesn't return invalid data
[one sentence]

**Status:**

[complete]

---

## 06 · Per-object state and shared state

Before running the second-pool experiment, complete the predictions.

**Pool B starts with active count:**
0
[complete]

**Its first successful request should use slot:**
0
[complete]

**Should using Pool B change Pool A's active count?**
No
[complete]

**Expected shared successful-request tally after the Pool B request:**
5
[complete]

**Actual output:**

```text
Pool B
Pool B active: 0
Pool B request 25 -> slot 0
Pool A active: 3
Pool B active: 1
Successful requests: 5
```

Complete the statements:

`m_beacons` is per-object state because each `BeaconPool` object has its own array.

`s_successfulRequests` is class-wide state because every `BeaconPool` object refers to the same tally.

---

## 07 · Boundary check

Use a fresh `BeaconPool` and temporarily request strength `0`.

**Prediction:**

- returned slot: 0[complete]
- active count afterwards: 0[complete]
- should the shared tally increase? 0[complete]

**Actual result:**

```text
Pool C
Pool C active: 0
Pool C request 25 -> slot 0
Pool A active: 3
Pool C active: 1
Successful requests: 6
```

[complete]

Restore the final `Main.cpp` afterwards.

---

## Final console check

Your final output should match the practical:

```text
Beacon pool lab

Connection check
Range to beacon: 25

Pool A
Start active: 0
Request 30 -> slot 0
Request 60 -> slot 1
Request 90 -> slot 2
Request 50 -> slot -1
Active beacons: 3
Successful requests: 3

Release and reuse
Released slot 1: true
Strength after release: 0
Request 75 -> slot 1
Active beacons: 3
Successful requests: 4

Pool B
Pool B active: 0
Pool B request 25 -> slot 0
Pool A active: 3
Pool B active: 1
Successful requests: 5
```

**Paste your final console output below:**

```text
Beacon pool lab

Connection check
Range to beacon: 25

Pool A
Start active: 0

Request 30 -> slot 0
Request 60 -> slot 1
Request 90 -> slot 2
Request 50 -> slot -1
Active beacons: 3
Successful requests: 3

Release and reuse

Pool A
Released slot 1: true
Strength after release: 0
Request 75 -> slot 1
Active beacons: 3
Successful requests: 4

Pool B
Pool B active: 0
Pool B request 25 -> slot 0
Pool A active: 3
Pool B active: 1
Successful requests: 5
```

**Does it match?**

[yes]

If no, record the remaining difference:

[not applicable]

---

## Short understanding check

Answer each in one or two sentences.

**1. Why can `Receiver.h` forward-declare `Beacon`?**
Because it is only using the variable, not changing it.
[complete]

**2. Why can `BeaconPool.h` not use only the same forward declaration for its array?**
It needs the full layout to use Beacons array.
[complete]

**3. What does `friend class BeaconPool;` grant, and what does it not grant?**
It lets BeaconPool use Beacons private and protected memebers, but does not allow ownership of them
[complete]

**4. Why are `poolA` and `poolB` independent even though they use the same class?**
they are two seperate objects and are each their own array.
[complete]

**5. Why can `successfulRequests()` be called using `BeaconPool::successfulRequests()`?**
it is static and belongs to the class.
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

## Optional stretch · `full()`

Complete only if attempted.

**Did you add `bool full() const;`?**

[yes / no / not attempted]

**Expected results:**

- new pool: `false`
- after three successful requests: `true`
- after one release: `false`

**Actual results:**

[complete / not attempted]

---

## Final checklist

- [ ] I created the solution and project from scratch.
- [ ] All seven source/header files are included in the project.
- [ ] The project builds with v145, C++17, `/W4`, Debug and x64.
- [ ] `Receiver.h` uses a forward declaration of `Beacon`.
- [ ] `Receiver.cpp` includes the complete `Beacon` definition before calling Beacon members.
- [ ] `BeaconPool.h` includes `Beacon.h` because it stores Beacon objects by value.
- [ ] `request()` validates strength, uses the first free slot and returns `-1` when it cannot serve a request.
- [ ] `release()` validates the index and resets released state.
- [ ] `activeCount()` reports the state of one pool only.
- [ ] `successfulRequests()` reports the shared class-wide tally.
- [ ] My final console output matches the practical.
- [ ] Temporary boundary-check edits have been restored.
- [ ] The final project builds successfully.

---

## Final note

One class-relationship concept I can now explain without copying the workbook:
friend allows a class to use another classes variables, but not own them
[complete]
