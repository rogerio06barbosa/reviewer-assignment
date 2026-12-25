# DA2026 — Project 1 (T07_G01): Reviewer Assignment via Max Flow

C++17 program that assigns scientific-article submissions to conference reviewers,
modelled as a **maximum-flow problem** and solved with the **Edmonds–Karp**
algorithm (BFS augmenting paths on the residual graph).

Team T07_G01 — Algorithms / Data Structures course (DA), 2026.

## Problem

Each submission needs a minimum number of reviews, each reviewer can do at most
a maximum number of reviews, and a reviewer may only review a submission when
their expertise matches the submission's domain. The program builds a flow
network, computes the maximum flow, and writes every assignment with flow 1.

```
source ──(minReviewsPerSubmission)──▶ submission ──(1, if expertise matches)──▶ reviewer ──(maxReviewsPerReviewer)──▶ sink
```

## Features

- **Max-flow assignment** — Edmonds–Karp (`O(V·E²)`), deterministic BFS order
  (outgoing edges sorted by destination id).
- **Assignment modes** (`GenerateAssignments`, 0–3), defined by how reviewer
  expertise may match submission domains:
  | Mode | Rule |
  |------|------|
  | 0 | No restriction — any reviewer can review any submission |
  | 1 | Primary expertise = primary domain only |
  | 2 | Primary expertise matches primary **or** secondary domain |
  | 3 | Any overlap between primary/secondary expertise and domains |
- **Risk analysis** (`RiskAnalysis`, K): removes reviewers and re-solves the
  max flow to find critical reviewers — those whose simultaneous absence
  (`K = 1`: individually) makes the required flow unattainable.
  Complexity `O(R·V·E²)` for `K = 1` (one max-flow run per reviewer).
- **Two interfaces**: interactive terminal menu and batch mode (below).
- Internal graph ids are remapped to contiguous indices, so large/sparse real
  ids do not inflate the graph.

## Project structure

```
Code/
├── CMakeLists.txt
├── Makefile                  # builds ./myProg
├── data_structures/Graph.h   # generic Graph / Vertex / Edge (header-only)
├── include/
│   ├── DataTypes.h           # Submission, Reviewer structs
│   ├── Parser.h              # CSV parsing (state machine)
│   ├── AssignmentNetwork.h   # network build, max flow, risk analysis, results
│   ├── EdmondsKarp.h         # Edmonds–Karp (header-only template)
│   └── Menu.h                # runInterface() / runBatch()
└── src/
    ├── Menu.cpp              # also contains main()
    ├── Parser.cpp
    └── AssignmentNetwork.cpp
Datasets/
├── input/                    # dataset1.csv … dataset14.csv
├── output/                   # expected outputs (output_dataset*.csv)
└── risk/                     # risk-analysis outputs for selected datasets
Documentation/                # Doxygen HTML/LaTeX (generated, see below)
Doxyfile
```

## Prerequisites

- A C++17 compiler (`g++`)
- `make` (optional) or CMake ≥ 3.10 (optional)

## Build

```bash
cd Code
make            # produces ./myProg
# or: cmake -B build && cmake --build build
```

## Run

Batch mode (non-interactive, recommended):

```bash
cd Code
./myProg -b ../Datasets/input/dataset1.csv output_dataset1.csv
```

Interactive mode (terminal menu: execute, list submissions/reviewers, view
parameters, generate results, run risk analysis):

```bash
./myProg
```

## Input format (CSV)

Sectioned file; lines starting with `#` switch section (or are ignored as
headers/comments):

```csv
#Submissions
#Id, Title, Authors,E-mail,Primary,Secondary
31, "The Eternal Wheel of Reincarnation", Ralph Kholer, kholer@gmail.com, 3, 4
87, "GoDiva: A PIM Architecture", Jeff Draper, draper@usc.edu, 1,
#
#Reviewers
#Id, Name, E-mail,Primary,Secondary
1, Jaqueline N. Chame, jchame@yahoo.com, 1,
2, Mary W. Hall, mhall@hotmail.edu, 1, 4
#Parameters
MinReviewsPerSubmission, 5
MaxReviewsPerReviewer, 4
PrimaryReviewerExpertise, 1
SecondaryReviewerExpertise, 0
PrimarySubmissionDomain, 1
SecondarySubmissionDomain, 1
#Control
GenerateAssignments, 1
RiskAnalysis, 0
OutputFileName, "output_dataset1.csv"
```

Empty primary/secondary fields are treated as absent (0).

## Output format

```csv
#SubmissionId,ReviewerId,Match
87, 1, 1
87, 2, 1
#ReviewerId,SubmissionId,Match
1, 87, 1
2, 87, 1
#Total: 2
#SubmissionId,Domain,MissingReviews
31, 3, 5
87, 1, 3
```

Assignments (submission → reviewer and reverse view), the total flow, and any
submission still missing reviews.

## Complexity (summary)

| Operation | Complexity |
|---|---|
| Parsing (`readInputFile`) | `O(L)`, L = input lines |
| Building the network | `O(R·S)` (every reviewer × submission pair) |
| Edmonds–Karp max flow | `O(V·E²)` |
| Risk analysis, K=1 | `O(R·V·E²)` |
| Writing results | `O(R + E)` |

## Documentation

Doxygen documentation (with per-function complexity notes in the source
comments) is generated into `Documentation/`:

```bash
doxygen Doxyfile   # HTML in Documentation/html, LaTeX in Documentation/latex
```
