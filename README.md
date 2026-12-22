# IoT Air Quality Simulator

A small C++17 simulation of an indoor air-quality monitoring system: a set of
sensors of different value types report to a central server on independent
schedules, and the server logs, aggregates and displays what arrives.

Written for the AP4A object-oriented programming course at UTBM (autumn 2026)
by a team of two. The point of the exercise was inheritance, polymorphism,
templates and the rule of three — so the design is deliberately classical
rather than modern C++.

```
          Scheduler  (one tick = 1 s, each sensor has its own period)
              │
   ┌──────────┼──────────┬──────────┐
Temperature Humidity   Sound      Light      : SensorTemplate<T> : Sensor
  (float)    (float)    (int)     (bool)
              │
            Server     ── console output · CSV logs · statistics · alerts
                       └─ data.js ──► web/dashboard.html
```

## Design

`Sensor` is an abstract base holding what every sensor has — id, type, period,
value range — and declaring the interface the scheduler and server rely on
(`generate`, `getValue`, `getNumericValue`, `getUnit`, `clone`).

`SensorTemplate<T>` sits between the base and the concrete sensors and carries
the measured value, whose type varies: `float` for temperature and humidity,
`int` for sound, `bool` for light. It converts that value to both a display
string and a double so the server can treat every sensor uniformly.

The four concrete sensors only implement how a reading is produced.

`Scheduler` owns the sensors, ticks once per second and calls each sensor when
its period comes round. `clone()` exists so the scheduler can be copied without
slicing — copying it deep-copies every sensor, which is what the copy
constructor demonstrates.

`Server` receives readings, prints them, appends to a per-type CSV file,
feeds a `Statistics` accumulator and raises an alert when a value leaves its
threshold band.

Each class implements a default constructor, a copy constructor, a destructor
and an assignment operator, and streams through an overloaded `operator<<`.

## Build

Needs CMake 3.10+ and a C++17 compiler.

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cd build && ./simulator
```

On Windows with MinGW, add `-G "MinGW Makefiles"` to the configure step.

CI builds on Ubuntu and Windows on every push and runs a short simulation to
check the log files are produced.

## Running it

Three prompts at startup:

| Prompt | Options |
| --- | --- |
| Display mode | `1` plain text, one line per reading · `2` console dashboard redrawn each cycle |
| Web dashboard | `o` to write `data.js` for the browser view, `n` otherwise |
| Cycles | Simulation length in seconds, default 20 |

`1`, `n`, `10` is enough to see it work.

### Web dashboard

Open `build/dashboard.html` in a browser, then run `simulator` from `build/`
and answer `o` to the second prompt. The page polls `data.js` and updates as
the simulation runs. Both files must be in the same directory, which is why
CMake copies the dashboard into the build directory.

## Output

Written to the working directory:

- `Temperature_log.csv`, `Humidity_log.csv`, `Sound_log.csv`, `Light_log.csv` —
  one row per reading, `Date;Id;Type;Valeur;Unite`, semicolon-separated,
  appended across runs
- `server_state.log` — final statistics and sensor list
- `data.js` — web mode only

## Alert thresholds

| Measurement | Min | Max |
| --- | --- | --- |
| Temperature | 19 °C | 25 °C |
| Humidity | 35 % | 65 % |
| Sound | — | 80 dB |

## Layout

```
src/
  main.cpp            Startup prompts, wiring, simulation run
  Sensor.h/.cpp       Abstract base
  SensorTemplate.h    Template holding the typed value
  Temperature/Humidity/Sound/Light   Concrete sensors
  Scheduler.h/.cpp    Owns the sensors, drives the cycle
  Server.h/.cpp       Reception, display, CSV, alerts
  Statistics.h/.cpp   Count, min, max, mean
web/dashboard.html    Browser view
```

## Limitations

- Single-threaded: the scheduler sleeps a second per cycle, so a long
  simulation takes that long in real time.
- Sensor values are random draws inside a plausible range, not a physical
  model — nothing is correlated with anything else.
- The web dashboard works by rewriting `data.js` on disk and having the page
  poll it. A socket would be the right answer; a file was the one that fitted
  the course constraints.
- The console interface is in French.

## License

MIT
