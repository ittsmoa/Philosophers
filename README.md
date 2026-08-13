*This project has been created as part of the 42 curriculum by moatieh.*

# Philosophers

## Description

The Philosophers project is a concurrency exercise based on the dining
philosophers problem. A number of philosophers sit around a table with one
fork between each pair. Every philosopher is represented by a separate POSIX
thread and must repeatedly eat, sleep, and think.

A philosopher needs two forks to eat. The simulation must prevent data races,
deadlocks, overlapping messages, and memory leaks. It stops when a philosopher
dies, or, when the optional meal limit is supplied, after every philosopher has
eaten the required number of times.

This implementation uses one mutex for every fork, a mutex for shared
simulation state, and a mutex for serialized output. The monitor runs in the
main thread and checks philosopher deadlines in milliseconds.

## Instructions

### Requirements

- A C compiler such as `cc`.
- POSIX threads (`pthread`), available on the 42 Linux environment.
- `make`.

### Compilation

Build the mandatory program with:

```sh
make
```

The resulting executable is called `philo`. Available Makefile targets are:

```sh
make        # Build the program
make clean  # Remove object files
make fclean # Remove object files and the executable
make re     # Rebuild everything
```

### Execution

```sh
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep \
	[number_of_times_each_philosopher_must_eat]
```

All time values are expressed in milliseconds and must be positive decimal
integers.

Example:

```sh
./philo 5 800 200 200
./philo 5 800 200 200 3
```

The optional last argument makes the simulation stop after every philosopher
has eaten at least that many times.

Each message follows the required format:

```text
timestamp_in_ms philosopher_id has taken a fork
timestamp_in_ms philosopher_id is eating
timestamp_in_ms philosopher_id is sleeping
timestamp_in_ms philosopher_id is thinking
timestamp_in_ms philosopher_id died
```

## Features

- One thread per philosopher.
- One mutex per fork.
- Synchronized simulation start.
- Deadlock prevention through asymmetric fork acquisition.
- Single-philosopher handling.
- Millisecond death monitoring.
- Optional meal-count termination.
- Serialized output with no overlapping state messages.
- Complete cleanup of allocated memory and initialized mutexes.

## Testing

### Basic scenarios

```sh
# One philosopher: one fork is available, so death is expected.
./philo 1 800 200 200

# The program should finish after three meals per philosopher.
./philo 2 800 200 200 3

# Tight timing: a death is expected.
./philo 4 310 200 100

# Stress test with many philosophers and a finite meal limit.
./philo 200 1000 2 2 2
```

For a simulation that is intentionally continuous, `timeout` can be used:

```sh
timeout 5 ./philo 5 800 200 200
```

The timeout exit status is expected in this case because no meal limit was
provided.

### Static and dynamic checks

```sh
norminette philo.h *.c
valgrind --leak-check=full ./philo 5 800 200 200 2
valgrind --tool=helgrind ./philo 5 10000 50 50 2
```

The expected result is no Norm errors, no memory leaks, and no reported
data races.

## Edge cases

- `number_of_philosophers == 1`: the philosopher can take only one fork and
  must eventually die.
- Very small `time_to_die`: the monitor must report death promptly.
- `number_of_times_each_philosopher_must_eat == 1`: the simulation should stop
  as soon as every philosopher completes one meal.
- Invalid argument count, zero values, negative values, non-digit characters,
  and values outside the supported positive integer range are rejected.
- Large philosopher counts are useful for checking synchronization and
  cleanup under load.

## Resources

- The official 42 Philosophers subject: dining-philosopher rules, required
  arguments, output format, and mandatory pthread/mutex constraints.
- POSIX `pthread_create`, `pthread_join`, and mutex documentation:
  <https://pubs.opengroup.org/onlinepubs/9699919799/>.
- Linux `gettimeofday` documentation:
  <https://man7.org/linux/man-pages/man2/gettimeofday.2.html>.
- Valgrind and Helgrind documentation:
  <https://valgrind.org/docs/manual/>.

### AI usage

AI was used only as a study and review aid: to explain the project
requirements, organize implementation notes, suggest test cases, and reason
about synchronization and edge cases. The final code, validation, and
decisions were reviewed against the official subject and tested locally.
