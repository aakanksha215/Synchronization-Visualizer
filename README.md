## Demo 1 — Race Condition
#### Expected: 4,000,000
#### Got:      1,156,704   ← 63% of work vanished

#### No error, no crash — just wrong results. This bug has caused real financial losses and system failures in production software.

## Demo 2 — Mutex
#### Race condition:  10.92ms  ← fast but WRONG
#### Mutex:          164.84ms  ← 15x slower but always correct

#### A mutex serializes threads — only one works at a time. The lesson: keep locked sections as short as possible.

## Demo 3 — Semaphore
#### 8 requests arrived simultaneously
#### Active count never exceeded 3/3
#### Each slot freed → exactly one new thread entered

## Demo 4 — Deadlock
#### Part 1: Both threads froze for 3 seconds → DEADLOCK CONFIRMED
#### Part 2: Same lock order → both completed instantly

#### The golden rule proved: always lock mutexes in the same order across all threads
