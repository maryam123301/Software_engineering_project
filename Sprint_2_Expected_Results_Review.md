# Sprint 2 – Expected Results Review (7 December 2026)

**Project:** Traffic Flow Optimization System  
**Sprint:** 2 (3–9 December 2026)  
**Prepared by:** Eman Rashid  
**Role:** Scrum Master + Developer  
**Purpose:** Review the expected outcomes and readiness of the 15 test cases prepared for Sprint 2.

## 1. Review scope
This review checks that each test case has a clear module, input/scenario, and expected result. It does **not** claim that the tests have been executed. Actual results remain `Not executed` until the team runs them and records evidence.

## 2. Reviewed test-case table

| Test ID | Module | Type | Input / scenario | Expected result | Execution status |
|---|---|---|---|---|---|
| TC-01 | BPR | Normal | Length 10, speed 5, capacity 10, flow 0 | Free-flow time = 2; travel time = 2 | Not executed |
| TC-02 | BPR | Normal | Length 10, speed 5, capacity 10, flow 10; alpha 0.15, beta 4 | Travel time = 2.3 | Not executed |
| TC-03 | BPR | Edge | Length 10, speed 5, capacity 0, flow 5 | Implementation fallback: free-flow time 2; congestion 0 | Not executed |
| TC-04 | BPR | Edge | Length 10, speed 0, capacity 10, flow 0 | Implementation fallback: free-flow time 1.0 | Not executed |
| TC-05 | Dijkstra | Normal | 0→1 cost 2; 1→2 cost 2; 0→2 cost 7 | Shortest path 0→1→2; total cost 4 | Not executed |
| TC-06 | Dijkstra | Normal | Nodes 0,1,2; directed edges 0→1 and 1→2; route 0→2 | Path contains the two directed edges in order | Not executed |
| TC-07 | Dijkstra | Edge | Nodes 0,1,2; only edge 0→1; route 0→2 | Empty path for unreachable destination | Not executed |
| TC-08 | Dijkstra | Edge | Invalid source or destination node ID | Empty path; no crash or invalid memory access | Not executed |
| TC-09 | Traffic signals | Normal | Incoming queues have lengths 2 and 5; call update() | Incoming edge with queue 5 is selected green | Not executed |
| TC-10 | Traffic signals | Normal | Several incoming edges have different queue lengths | Only selected incoming edge is green; others red | Not executed |
| TC-11 | Traffic signals | Edge | All incoming queues are empty; call update() | All incoming edges red; no active edge | Not executed |
| TC-12 | Config loader | Normal | Load supplied Custom Network Input.txt | Sample declares 6 nodes, 15 road records, 14 vehicle events | Not executed |
| TC-13 | Config loader | Edge | Attempt to load a missing configuration file | Clear file-open failure; no crash | Not executed |
| TC-14 | Input validation | Edge | Configuration contains a malformed/incomplete road row | Invalid input rejected safely; no partial valid-looking network | Not executed |
| TC-15 | Input validation | Edge | Out-of-range endpoints or negative road values / invalid vehicle IDs | Invalid record rejected with a clear error | Not executed |

## 3. Review findings and follow-up
- The table covers BPR travel time, Dijkstra routing, adaptive traffic signals, configuration loading, and input validation.
- TC-03 and TC-04 document the current implementation's fallback behaviour; confirm that this is the intended requirement with the team.
- TC-08 should be checked against the current Dijkstra API behaviour for invalid node IDs.
- TC-13 to TC-15 are validation-focused cases. They may expose missing validation in the current loader; record failures as defects rather than changing expected results to match faulty behaviour.
- Run the tests against the current `develop` branch / integrated version and record actual output, date, tester, and commit/PR reference.

## 4. Execution record
| Measure | Count |
|---|---:|
| Test cases reviewed | 15 |
| Ready for execution (subject to code/test harness) | 15 |
| Executed | 0 |
| Passed | 0 |
| Failed | 0 |

## 5. Scrum Master daily record – 7 December
**Standup prompts for each member**
1. What did you complete since the last standup?
2. What will you work on today?
3. Are you blocked by anything?

**Record actual updates here:**
| Member | Yesterday's progress | Today's plan | Blocker | ClickUp status |
|---|---|---|---|---|
| Eman | Reviewed expected results for 15 test cases | Follow up on test execution readiness and board updates | To be confirmed | In Progress |
| Fatima | Ask member to confirm | Ask member to confirm | Ask member to confirm | Update after standup |
| Anousha | Ask member to confirm | Ask member to confirm | Ask member to confirm | Update after standup |
| Fourth member (“You” in guide) | Ask member to confirm | Ask member to confirm | Ask member to confirm | Update after standup |

## 6. ClickUp update
**Task:** Review Expected Results for 15 Sprint 2 Test Cases  
**Assignee:** Eman Rashid  
**Suggested due date:** 7 December 2026  
**Status:** In Review after the document is attached; keep In Progress if review is still underway.

**Comment to add:**
> Reviewed the expected outcomes and coverage of the 15 Sprint 2 test cases. The cases cover BPR, Dijkstra, traffic signals, configuration loading and input validation. Tests have not yet been executed; actual results will be added after running them against the current integrated version.

## 7. GitHub contribution
Add this review document alongside `Sprint_2_Test_Cases_Eman.md` in the repository's existing documentation folder (use `Project_Documentation/` if that is the folder already used). Commit it on a feature branch and open a Pull Request to `develop`. Do not push directly to `main`.

**Suggested branch:** `feature/sprint-2-expected-results-review`  
**Suggested commit:** `Review Sprint 2 test case expected results`

## 8. Definition of completion
- Expected outcomes and test inputs reviewed for all 15 cases.
- Any ambiguous or implementation-dependent expectations flagged.
- No test is marked Pass/Fail without execution evidence.
- Standup updates and blockers recorded in ClickUp.
- Review file committed and PR opened for peer review.
