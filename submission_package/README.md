# COMP1028-Document-Search-Engine

**C-based Document Search and Information Retrieval System**

A document search engine implemented in C. The system loads a collection of text documents, preprocesses text, builds an inverted index, ranks search results, exports reports, and supports saving and restoring persistent indexes.

---

## 1. Project Overview

The project consists of the following modules:

| Module | Name | Main source file |
|---|---|---|
| M1 | Document Loader | `src/loader.c` |
| M2 | Tokenizer & Preprocessing | `src/tokenizer.c` |
| M3 | Inverted Index | `src/inverted_index.c` |
| M4 | Query Ranking | `src/query_ranker.c` |
| M5 | UI Menu & Report Export | `src/ui_report.c` |
| Additional | Persistent Index | `src/inverted_index.c` |
| Additional | Linear Scan Benchmark | `tests/benchmark.c` |

## 2. Module Details

### M1 Document Loader Module

**File:** `src/loader.c`

Responsibilities:
- Read documents from a specified directory.
- Assign a unique `doc_id` to each document.
- Store document names, file paths and content.
- Count the total number of loaded documents.
- Handle empty files, nonexistent directories and file-reading errors.
- Manage document memory allocation and cleanup.

### M2 Tokenizer & Preprocessing Module

**File:** `src/tokenizer.c`

Responsibilities:
- Convert English text to lowercase.
- Treat whitespace and punctuation as token separators.
- Split text into individual word tokens.
- Discard empty tokens.
- Remove stopwords.
- Calculate word frequency and unique word count.

The same `tokenize_text()` function is used for both document text and user queries to ensure consistent normalization.

#### Stopword Removal

The fixed English stopword list is:

```text
a, an, and, are, as, at, be, by, for, from,
has, he, in, is, it, its, of, on, that, the,
to, was, were, will, with
```

Example:

Input:

```text
The computer is very interesting and useful.
```

Output:

```text
computer
very
interesting
useful
```

#### Text Normalization Steps

1. Convert characters to lowercase.
2. Treat whitespace and punctuation as separators.
3. Split text into individual tokens.
4. Discard empty tokens.
5. Remove stopwords.

#### Word Statistics

The tokenizer supports:
- Total token count after stopword removal.
- Number of unique words.
- Frequency of a specified word.
- Word frequency summaries.

**Testing:** 18 test cases passed, with 0 failures.

### M3 Inverted Index Linked List Module

**File:** `src/inverted_index.c`

Responsibilities:
- Create and manage an inverted index.
- Map each indexed term to its posting list.
- Store document references using linked lists.
- Record `doc_id` and term frequency for each posting.
- Look up posting lists by term.
- Calculate index statistics.
- Release dynamically allocated memory.

Each posting node stores the document ID and the frequency of the corresponding term in that document.

### M4 Query Ranking Module

**File:** `src/query_ranker.c`

Responsibilities:
- Accept user search queries.
- Normalize query text using the tokenizer.
- Retrieve matching posting lists.
- Collect matching documents.
- Calculate document relevance scores.
- Sort search results.
- Support Top-N result display.
- Provide a linear scan search implementation for benchmarking.

#### Scoring Rule

The relevance score is calculated by summing the term frequencies of the unique query terms appearing in a document:

```text
Score(document) = Σ TF(term, document)
```

Where:
- `TF(term, document)` is the frequency of a query term in that document.
- Duplicate query terms are counted only once.

#### Ranking Rules

1. Documents are sorted by score in descending order.
2. Documents with equal scores are sorted by `doc_id` in ascending order.

### M5 UI Menu & Report Export Module

**File:** `src/ui_report.c`

Responsibilities:
- Provide an interactive console menu.
- Accept user input.
- Load document collections.
- Build and display indexes.
- Display collection and index statistics.
- Search documents and display ranked results.
- Export search reports to TXT files.
- Handle invalid inputs and file errors.

The menu provides the following options:

```text
1. Load Collection
2. Build Index
3. Show Statistics
4. Search Documents
5. Save Report
6. Exit
7. Save Index to File
8. Load Index from File
```

## 3. Persistent Index

The system supports saving an inverted index to a text file and restoring it in a later program session.

The persistence functionality is implemented in `src/inverted_index.c`.

### Supported Operations

- Save an existing index to a specified file.
- Load a previously saved index.
- Save and restore term frequencies and document IDs.
- Save and restore an empty index.
- Reject malformed or corrupted index files.
- Reject duplicate terms and invalid document IDs.
- Handle nonexistent files and invalid file paths.

When loading an index through the interactive menu, the document collection must be loaded first so that posting document IDs can be validated against the current collection.

### Index File Format

The saved index uses a versioned text format.

Example:

```text
DOCSEARCH_INDEX 1
TERMS 2
TERM computer 2
POST 1 3
POST 2 1
TERM science 1
POST 2 2
ENDINDEX
```

Format description:

| Element | Meaning |
|---|---|
| `DOCSEARCH_INDEX 1` | File format identifier and version |
| `TERMS` | Number of indexed terms |
| `TERM` | Term and number of postings |
| `POST` | Document ID and term frequency |
| `ENDINDEX` | Marks the end of the index |

The persistence format stores the inverted index rather than the original document text. The original document collection must therefore be loaded separately.

### Persistence Testing

The persistent index test suite covers:
- Saving and loading an index.
- Restoring term frequencies.
- Saving and loading an empty index.
- Rejecting corrupted index files.
- Rejecting duplicate terms.
- Rejecting invalid document IDs.
- Handling nonexistent files and invalid save paths.

**Test result: 15 passed, 0 failed.**

A large-dataset save-and-reload workflow was also tested using the BBC Sport collection.

## 4. Linear Scan Baseline and Benchmark

**File:** `tests/benchmark.c`

The project implements two search approaches:

1. **Linear Scan:** Examines the documents to find matching query terms.
2. **Inverted Index:** Uses indexed posting lists to retrieve matching documents.

The benchmark compares their correctness and search performance.

### Correctness Verification

Before measuring performance, the benchmark compares the results returned by both methods.

The benchmark reports `Correctness: PASS` when both methods return identical results.

### Benchmark Dataset

The BBC Sport dataset was used for large-scale testing.

| Dataset property | Value |
|---|---:|
| Text documents | 737 |
| Total raw words | 260,080 |
| Unique indexed terms | 13,334 |
| Search query | `football` |
| Search repetitions | 100 |

The dataset was originally organized into category subdirectories. It was flattened into one directory before testing because the document loader reads files directly from the specified directory rather than recursively scanning subdirectories.

The raw word count uses the project's token-delimiter rules. It is therefore not necessarily identical to the count reported by external word-count utilities.

### Benchmark Command

Compile the benchmark:

```bash
make benchmark
```

Run the benchmark:

```bash
./benchmark ~/Desktop/bbcsport_flat "football" 100
```

The arguments are:

```text
./benchmark [collection_directory] [query] [repetitions]
```

### GCC Benchmark Results

The following results were obtained using GCC on macOS with the BBC Sport dataset:

| Metric | Result |
|---|---:|
| Documents | 737 |
| Raw words | 260,080 |
| Unique indexed terms | 13,334 |
| Correctness | PASS |
| Index construction time | 2.907076 seconds |
| Linear scan total time | 2.072174 seconds |
| Linear scan average time | 0.020721740 seconds/query |
| Inverted index total time | 0.003016 seconds |
| Inverted index average time | 0.000030160 seconds/query |
| Speedup | **687.06 times** |

The benchmark measures index construction separately from repeated search operations. Timing values are experimental results and may vary depending on hardware, compiler and system conditions.

### Benchmark Output

The complete GCC benchmark output was saved as:

```text
bbcsport_benchmark_gcc.txt
```

The benchmark results demonstrate the search-time advantage of using an inverted index for this tested collection and query.

## 5. Build and Run

### Requirements

- C compiler supporting C99.
- GCC or a compatible compiler.
- GNU Make.
- macOS or Linux environment.

### Compile the Main Program

```bash
make
```

### Run the Program

```bash
./search_engine
```

### Run All Unit Tests

```bash
make test
```

### Build the Benchmark

```bash
make benchmark
```

### Clean Generated Files

```bash
make clean
```

The Makefile uses the following compilation flags:

```text
-std=c99 -Wall -Wextra -Iinclude
```

These enable C99 compatibility, common compiler warnings and the project's header-file directory.

## 6. Testing Summary

The project includes eight unit test programs.

| Test program | Coverage | Result |
|---|---|---|
| `test_loader` | Document loading and cleanup | PASS |
| `test_tokenizer` | Text preprocessing and word statistics | 18/18 |
| `test_inverted` | Inverted index operations | PASS |
| `test_query1` | Query handling and result display | 0 failures |
| `test_query2` | Scoring and ranking | PASS |
| `test_ui` | UI and report export | 0 failures |
| `test_persistent` | Index saving and loading | 15/15 |
| `test_linear` | Linear scan correctness | 9/9 |

### GCC Verification

The following commands completed successfully:

```bash
make clean
make
make test
```

All eight test programs completed without reported test failures.

### AddressSanitizer Verification

The eight test programs were also compiled using Apple Clang with AddressSanitizer.

The tests completed without reported AddressSanitizer memory-access errors.

**Platform limitation:** LeakSanitizer's `detect_leaks` option was not supported by the tested macOS environment.

## 7. Memory Management

The project uses dynamic memory allocation for document content, tokens, index terms, posting lists and search results.

Memory management responsibilities include:
- Allocating memory for documents and tokens.
- Managing linked-list nodes.
- Releasing posting lists and index structures.
- Releasing search result sets.
- Handling NULL pointers and invalid inputs safely.
- Cleaning up resources when file operations fail.

The project includes tests for NULL inputs, empty files, empty indexes and invalid file operations.

## 8. Complexity Considerations

The following describes the general algorithmic costs. Actual performance depends on the implementation details and dataset.

| Operation | General complexity |
|---|---|
| Loading documents | Proportional to the total input size |
| Tokenization | Proportional to the number of input characters |
| Linear scan search | Requires examining the document collection |
| Inverted index search | Depends on term lookup and the sizes of the matching posting lists |
| Saving an index | Proportional to the amount of indexed data |
| Loading an index | Proportional to the amount of serialized index data |

The inverted index reduces the need to repeatedly scan every document for each query by maintaining term-to-document relationships.

## 9. Repository Structure

```text
COMP1028-Document-Search-Engine/
│
├── include/
│   ├── loader.h
│   ├── tokenizer.h
│   ├── inverted_index.h
│   ├── query_ranker.h
│   └── ui_report.h
│
├── src/
│   ├── main.c
│   ├── loader.c
│   ├── tokenizer.c
│   ├── inverted_index.c
│   ├── query_ranker.c
│   └── ui_report.c
│
├── tests/
│   ├── benchmark.c
│   └── test_cases/
│       ├── loader_test.c
│       ├── tokenizer_test.c
│       ├── inverted_index_test.c
│       ├── query_ranker_test.c
│       ├── query_scoring_test.c
│       ├── ui_report_test.c
│       ├── persistent_index_test.c
│       └── linear_scan_test.c
│
├── Makefile
├── .gitignore
└── README.md
```

## 10. Limitations and Future Improvements

Potential improvements include:
- Adding recursive directory traversal to the document loader.
- Expanding test coverage for additional query-ranking edge cases.
- Performing memory-leak checks in a Linux environment with a supported leak checker.
- Testing the complete build and execution workflow in the course's WSL/Linux environment.
- Improving search performance and index storage efficiency for larger collections.

## 11. Project Repository

GitHub repository:

https://github.com/haysf1/COMP1028-Document-Search-Engine.git

## 12. Final Demonstration Video

**Group demonstration video:** [https://numcmy-my.sharepoint.com/:v:/r/personal/haysf1_nottingham_edu_my/_layouts/15/stream.aspx?id=%2Fpersonal%2Fhaysf1%5Fnottingham%5Fedu%5Fmy%2FDocuments%2FCOMP1028%20Individual%20Contribution%20Video%20Recording%2Emov&share=cQrQ1qu9pigQRKqfZCm3b5bbEgUB7j6KPaivONFuAiQluPMCUw]

The demonstration covers:
- Project compilation and execution.
- Document collection loading.
- Inverted index construction.
- Search queries and ranked results.
- Top-N result display.
- Report export.
- Persistent index saving and loading.
- Linear scan versus inverted index benchmark.
- Handling queries with no matching documents.

## 13. Supplementary Software Deliverables

A supplementary software delivery package for the COMP1028 Group 5 Document Search Engine project is available in GitHub Releases.

Release: v1.0.1

The original source code and related project files were completed before the Moodle submission deadline, and the application was successfully compiled and run on macOS.

This supplementary package provides a Windows executable (search_engine.exe) to support running the application on Windows. It also includes the existing C source code, header files, Makefile, build instructions, unit tests and test fixtures for convenient access and review.

Download and Run

1. Open the latest GitHub Release.
2. Download the ZIP archive[https://github.com/haysf1/COMP1028-Document-Search-Engine/releases/download/v1.0.1/COMP1028_Group5_Software_Deliverables.zip]
3. Extract the archive.
4. Run search_engine.exe on Windows.
