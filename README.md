# AI practicals in C and C++

63 standalone exercises. Each directory includes the question, C11 and C++17 solutions, and a verified sample run.

From a question directory on Linux or Git Bash:
```sh
gcc -std=c11 solution.c -lm -o lab && ./lab < input.txt
g++ -std=c++17 solution.cpp -o lab && ./lab < input.txt
```

## Study guides

Every problem folder now includes a README with the original question, scenario explanation, algorithm, input, source walkthrough, sample calculation, exact sample outputs, complexity and viva questions. PS23 has separate C and C++ input formats.

## Practice with different inputs

Each folder includes two worked cases. Edit a copy of `input.txt` to try your own problem instance. Compare the reported route, assignment or objective with the changed data. Multiple inputs can legitimately produce the same best solution.

For GA, PSO and ACO exercises from PS24 to PS58 (except PS42), the sample begins with `20 custom`. The first number sets the iteration budget. The following lines define the actual instance, such as costs, traffic volumes, demands or pixel intensities. Each question README specifies their order. A plain iteration count still selects the built-in reference instance.

**PS42 uses a different input.** Enter the sun's zenith angle, such as `22`, to optimize tilt for that sunlight condition. Enter `40 0 30 8 40` to use a 40° zenith, a 0–30° panel range, 8 kWh peak energy and 40 PSO iterations. The panel then stops at 30°, producing approximately 7.8785 kWh.

Run `python verify.py PS42` for one exercise or `python verify.py` for the entire repository. The checker requires Python 3, GCC and G++. It builds both versions in a temporary directory and checks the published outputs.

## Problem index

- [PS01 — Ambulance dispatch](PS01/)
- [PS02 — Connect-3](PS02/)
- [PS03 — Campus evacuation](PS03/)
- [PS04 — Hospital delivery robot](PS04/)
- [PS05 — Water network connectivity](PS05/)
- [PS06 — Smart city navigation](PS06/)
- [PS06A — Warehouse grid A*](PS06A/)
- [PS07 — Tourist route with A*](PS07/)
- [PS08 — Greedy tourist route](PS08/)
- [PS09 — Warehouse goal stack](PS09/)
- [PS10 — Smart home goal stack](PS10/)
- [PS11 — Hospital admission goal stack](PS11/)
- [PS12 — Symposium partial-order plan](PS12/)
- [PS13 — Tic-tac-toe](PS13/)
- [PS14 — Examination timetable](PS14/)
- [PS15 — Classroom capacity](PS15/)
- [PS16 — Hospital shifts](PS16/)
- [PS17 — Map coloring](PS17/)
- [PS18 — Airline crew assignment](PS18/)
- [PS19 — Job-shop scheduling](PS19/)
- [PS20 — Delivery assignment](PS20/)
- [PS21 — Student project groups](PS21/)
- [PS22 — N-Queens](PS22/)
- [PS23 — Delivery tour](PS23/)
- [PS24 — Employee-task matching](PS24/)
- [PS25 — Exam timetable optimization](PS25/)
- [PS26 — Electric fleet delivery](PS26/)
- [PS27 — Production makespan](PS27/)
- [PS28 — Virtual machine allocation](PS28/)
- [PS29 — Traffic signal timing](PS29/)
- [PS30 — Generator dispatch](PS30/)
- [PS31 — Network routing](PS31/)
- [PS32 — Feature selection](PS32/)
- [PS33 — Neural network hyperparameters](PS33/)
- [PS34 — Wireless sensor placement](PS34/)
- [PS35 — Traffic signal timing](PS35/)
- [PS36 — Electric fleet delivery](PS36/)
- [PS37 — Virtual machine allocation](PS37/)
- [PS38 — Sensor coordinates](PS38/)
- [PS39 — Generator dispatch](PS39/)
- [PS40 — Production allocation](PS40/)
- [PS41 — Water pumping allocation](PS41/)
- [PS42 — Solar tilt](PS42/)
- [PS43 — Neural network hyperparameters](PS43/)
- [PS44 — Feature selection](PS44/)
- [PS45 — Network routing](PS45/)
- [PS46 — Image intensity thresholds](PS46/)
- [PS47 — ACO delivery tour](PS47/)
- [PS48 — ACO ambulance route](PS48/)
- [PS49 — ACO communication route](PS49/)
- [PS50 — ACO tourist itinerary](PS50/)
- [PS51 — ACO production sequence](PS51/)
- [PS52 — ACO warehouse navigation](PS52/)
- [PS53 — ACO electric vehicle route](PS53/)
- [PS54 — ACO pipeline network](PS54/)
- [PS55 — Feature selection](PS55/)
- [PS56 — Image intensity thresholds](PS56/)
- [PS57 — Tower placement](PS57/)
- [PS58 — Ant-colony exam timetable](PS58/)
- [PS59 — Warehouse grid A*](PS59/)
- [PS60 — Warehouse grid greedy search](PS60/)
- [PS61 — College timetable search](PS61/)
- [PS62 — College timetable CSP](PS62/)
