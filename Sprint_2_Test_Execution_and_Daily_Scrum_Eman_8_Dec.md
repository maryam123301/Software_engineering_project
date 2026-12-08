# Sprint 2 – Test Execution and Daily Scrum Log
**Date:** 8 December 2026  
**Project:** Traffic Flow Optimization System  
**Prepared by:** Eman Rashid  
**Role:** Scrum Master + Developer

> This is a plan and tracking record, not proof of completed work. Record only updates confirmed by the team and tests actually executed.

## 1. Eman's developer task – execute the 15 test cases
Continue from `Sprint_2_Test_Cases_Eman.md` and the 7 December expected-results review.

- Check out the current integrated project version and confirm build/run instructions.
- Identify which cases can be executed with the available code and test harness.
- Run executable cases and record actual output, date, tester and evidence.
- Keep unexecuted cases marked `Not Run`.
- Log failures and missing validation as issues. Do not mark a test Pass without observed evidence.

| Test IDs | Module | Today's action | Initial status |
|---|---|---|---|
| TC-01–04 | BPR travel time | Run/verify calculations and record observed output | Not Run |
| TC-05–08 | Dijkstra routing | Test reachable, alternative-route and invalid/unreachable cases | Not Run |
| TC-09–11 | Traffic signals | Check queue-based green selection and all-empty case | Not Run |
| TC-12–15 | Configuration/input validation | Check valid file, missing file, malformed row and invalid values | Not Run |

## 2. Scrum Master – daily standup
Ask every member:
1. What did you complete since the last update?
2. What will you work on today?
3. Are you blocked?

| Member | Confirm today's focus | What Eman should check |
|---|---|---|
| Fatima | Dynamic structures and memory-safety work | Code changes, tests, branch/PR, blockers |
| Anousha | Product backlog and Sprint 3 acceptance criteria | Story decisions, priorities, pending decisions |
| Fourth developer (“You” in the guide) | Input validation and unit tests | Invalid IDs/negative values, test evidence, blockers |
| Eman | Test execution and sprint coordination | Actual results, ClickUp updates, burndown |

Fill in progress only after asking each member.

## 3. ClickUp task – developer work
**Title:** Execute and Record Sprint 2 Test Cases – 8 Dec  
**Assignee:** Eman Rashid  
**Priority:** High  
**Due date:** 8 December 2026  
**Status:** In Progress

**Description:**
- Run executable cases from the 15 prepared test cases against the current integrated project.
- Record actual outputs and evidence.
- Keep unexecuted cases marked Not Run.
- Log failures and validation gaps for follow-up.

**Comment (post only after starting):**
> Started execution of the 15 Sprint 2 test cases against the current project version. Actual outputs and evidence are being recorded. Unexecuted cases remain marked Not Run; failures and validation gaps will be logged for follow-up.

## 4. ClickUp task – Scrum Master work
**Title:** Sprint 2 Daily Standup and Board Update – 8 Dec  
**Assignee:** Eman Rashid  
**Due date:** 8 December 2026  
**Status:** In Progress until completed

Activities:
- Collect updates from Fatima, Anousha and the fourth developer.
- Update statuses and due dates based on confirmed progress.
- Record blockers and their owners.
- Check the Sprint 2 burndown chart.
- Follow up on tasks due before Sprint 2 ends.

## 5. GitHub documentation
Save this Markdown file in the repository's existing documentation folder; avoid creating a duplicate folder.

Suggested branch: `feature/sprint-2-test-execution-log-8-dec`  
Suggested commit: `Add Sprint 2 test execution log for 8 Dec`  
Pull Request base: `develop`

Commit only after placing the file in the correct repository. Do not mark tests passed without observed results.

## 6. Definition of done
- [ ] Standup updates collected from all members.
- [ ] ClickUp board and blockers updated.
- [ ] Burndown checked and screenshot saved if required.
- [ ] Executable test cases run and actual outputs recorded.
- [ ] Unrun cases remain Not Run.
- [ ] Failures/validation gaps recorded as follow-up issues.
- [ ] Markdown log committed and PR opened for review.
