*This project has been created as part of the 42 curriculum by fgoncal2.*

# Codexion

## Description

Codexion is a multithreaded simulation in C, modelled on the classic
dining philosophers problem. N coders sit in a circle with N dongles
between them. To compile, a coder needs both the dongle on their left
and the dongle on their right. The cycle is: take both dongles,
compile, release them, debug, refactor, repeat.

A coder burns out if they do not *start* a compile within
`time_to_burnout` milliseconds of the start of their last compile (or
of the start of the simulation). The simulation stops as soon as a
coder burns out, or when every coder has compiled at least
`number_of_compiles_required` times.

Each coder runs in its own thread. A separate monitor thread watches
for burnouts and reports them within 10 ms of the deadline. When
coders compete for dongles, access is arbitrated by a scheduler:
either FIFO (first request first) or EDF (earliest burnout deadline
first). A released dongle also stays unavailable for a cooldown
period before it can be taken again.

## Instructions

Build with:

```bash
make
```

Run with:

```bash
./codexion number_of_coders time_to_burnout time_to_compile \
time_to_debug time_to_refactor \
number_of_compiles_required dongle_cooldown scheduler
```

- All times are in milliseconds.
- `scheduler` is either `fifo` or `edf`.
- Example: `./codexion 4 2000 200 200 200 3 0 fifo`

Each log line is `timestamp_in_ms coder_id message`, where the
message is one of `has taken a dongle`, `is compiling`,
`is debugging`, `is refactoring` or `burned out`. Nothing is printed
after a burnout.

Invalid arguments (wrong count, non-numeric, negative, overflow, an
unknown scheduler) are rejected before the simulation starts.

## Blocking cases handled

### One thread per coder, one monitor thread

Every coder is a thread running the same routine; the monitor is a
separate thread that only observes. It never touches dongles. It
checks every coder roughly every millisecond — copy
`last_compile_start` under that coder's lock, unlock, compare with
the current time — so a burnout is logged 1–3 ms after the deadline,
inside the 10 ms tolerance.

Compile bookkeeping follows the subject's wording: the last-compile
timestamp is recorded when a compile *starts* (burnout is counted
from the start), and the compile counter increases when a compile
*ends*. Both updates are wrapped in a per-coder mutex because the
monitor reads them from another thread, and the lock is never held
during a sleep, so the monitor is never kept waiting.

### Deadlock prevention

If every coder grabbed their left dongle and waited for the right
one, the chain 1 → 2 → 3 → 4 → 1 would deadlock. Two rules prevent
it, each breaking a different Coffman condition:

- **Both dongles or none.** A coder only takes the pair if both are
  free (and past cooldown); otherwise it holds nothing while
  waiting. This breaks *hold and wait*.
- **Lock ordering.** Checking the pair means locking two dongle
  mutexes, always the one with the lower array index first, held
  only for the quick check and never during a compile. A circular
  wait would need someone holding a higher index while waiting for a
  lower one, which the rule never allows. This breaks *circular
  wait*. Coder 1, whose left dongle is the last one, ends up locking
  in the opposite order to everyone else without needing a special
  case.

The rejected alternative — coder 1 picks up in reverse order and
everyone keeps one dongle while waiting — also avoids deadlock, but
a waiting coder then blocks a neighbour without compiling. With 4
coders and a 200 ms compile, a bad start serialises everyone and
someone can burn out even when the parameters are feasible.

Deadlock prevention is not starvation prevention: with simple
polling, a neighbour that releases and retries can win every time.
Fairness is the scheduler's job.

### The scheduler: one heap, two policies

Waiting coders are ordered by a binary heap, so the most urgent
request is always at index 0. An entry holds a pointer to the real
coder (a copy would go stale and copy a mutex) and a `long`
priority. One heap serves both modes, smallest first: FIFO stores an
arrival number, EDF stores the burnout deadline
(`last_compile_start + time_to_burnout`), which does not fit in an
`int`.

Coders join the dongle's queue and check in 1ms intervals to see if its their turn to take the dongle.
When using EDF a situation would arrive where if two coders about to burnout in the same time frame it would cause a slow chain that ended with someone burning out.A tie breaker was implemented that allows for the one with uneven id to go first and a last step would let the one with the lower id to go first in case they were both uneven or both even.

### Cooldown

Each dongle records `released_at`, a moment; `dongle_cooldown` is a
length. A dongle can be taken only if it is free and
`now - released_at >= dongle_cooldown`, checked while both dongle
mutexes are held because a neighbour may be writing those fields.
`released_at` starts at 0, so a never-used dongle is available
immediately. Both dongles of a pair share one `released_at` reading,
because two clock reads can differ.

### Stopping cleanly

The stop flag only ever goes from 0 to 1, and only through one
function. `my_print` checks it *after* taking the print lock —
checking before would leave a gap where the monitor prints the
burnout between a coder's check and its print — and the burnout
message is printed while holding that same lock, so no coder line
can slip in after it. Lock order is always print lock first, then
the stop-flag lock, never the reverse.

Sleeps are interruptible: the sleep helper naps in 1 ms steps,
reading the clock rather than counting naps (each nap runs slightly
long, and the error would add up), and returns early when the
simulation is over. A burnout at 312 ms now exits at about 0.31 s;
before this, the program took 2.5 s to die.

### Edge cases

- **One coder:** left and right are the same dongle, so "lock both"
  would lock the same mutex twice and hang. The lone coder logs one
  dongle and waits for the monitor to report the burnout; it never
  tries to take the pair. It waits on the stop flag rather than
  sleeping for `time_to_burnout`, because the monitor is the only
  one who decides when the simulation ends.
- **`number_of_compiles_required = 0`:** "every coder has compiled
  at least 0 times" is already true, so the monitor ends the simulation
  on its first check. A few log lines may appear before that, because the
  coders start before the monitor.
- **Argument parsing:** a hand-written `to_int` accepts digits only
  and checks against `INT_MAX` after every digit. `atoi` cannot
  report errors: it returns 0 for `abc`, accepts `12abc`, and
  overflow is undefined.
- **Partial init failure:** if creating mutex *i* fails, only the
  first *i* are destroyed before freeing — destroying a mutex that
  was never initialised is undefined behaviour. The same care applies
  to threads: if creating thread *i* fails, the stop flag is set and
  only the *i* running threads are joined.

## Thread synchronization mechanisms

There is one lock per kind of shared data: each dongle, each coder's
compile info, printing, and the stop flag — so unrelated work never
waits on the same lock.There are no globals: each coder holds a pointer to the
simulation struct, which is also how a thread function that receives
a single `void *` reaches everything it needs.

Mutexes are used to avoid races: a thread locks down the info, uses it and then unlocks it so that another thread can access it.

The monitor oversees the coder threads but those threads don't know about the monitor.The only info the coders get from the monitor is the stop sign put up when the simulation stopped.

## Testing

```bash
make re && ./codexion 5 2000 200 200 200 3 0 fifo
./codexion 4 2000 200 200 200 3 0 edf
./codexion 1 800 200 200 200 3 0 fifo    # lone coder burns out, no hang
./codexion 3 1500 100 100 100 4 300 edf  # cooldown + EDF fairness
```

Runs were also checked with a log validator (dongle conflicts,
cooldowns, burnout precision) and repeated many
times, including a `-fsanitize=thread` build, because one clean run
does not prove there are no races.MacOS leaks was used to test the leaks on my personal macbook, it shows no leaks and neither does Valgrind.

## Resources

- POSIX threads documentation (`pthread_create`, `pthread_join`,
  mutexes, condition variables) — man pages.
- Coffman's four deadlock conditions.
- Binary heap operations (sift-up / sift-down).

### AI Usage

AI was used as a study aid: to explain concepts, review design
decisions against the subject, and help build a self-evaluation
checklist and this README's structure from my own notes in Notion. The code
was written and debugged by me, and I can explain every part of it.