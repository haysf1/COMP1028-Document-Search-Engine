# COMP1028-Document-Search-Engine
C-based Document Search and Information Retrieval System

## Module Overview M1–M5

### M1 Document Loader Module

**Branch:** `feature/loader`
**File:** `src/loader.c`

**Responsibilities:**
- Read the specified document collection.
- Assign a unique `doc_id` to each document.
- Store document name, file path and basic metadata.
- Count the total number of documents.
- Handle exceptions: non-existent files, empty files, read failures, etc.
- Manage the total document count and document metadata uniformly.

### M2 Tokenizer & Preprocessing Module

**Branch:** `feature/tokenizer`
**File:** `src/tokenizer.c`

**Responsibilities:**
- Convert English text to lowercase.
- Remove punctuation marks.
- Split text into word tokens.
- Filter out empty tokens.
- Apply stopword removal.
- Calculate word frequency and unique word count.

**Important constraint:**
The exact same normalization rules must be applied to both document text and user query text. If the rules are different, a word present in a document may not be matched during query search.

#### Stopword Removal

The tokenizer applies stopword removal after converting the input text into lowercase tokens.

The following fixed English stopword list is used:

```text
a, an, and, are, as, at, be, by, for, from,
has, he, in, is, it, its, of, on, that, the,
to, was, were, will, with
```

Tokens matching the stopword list are removed from the final token list.

Stopword removal is applied consistently to both document text and user query text to ensure identical text normalization.

The stopword list is fixed and deterministic. It is defined internally in `src/tokenizer.c`.

**Example:**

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
2. Treat whitespace and punctuation as token separators.
3. Split the input into individual tokens.
4. Discard empty tokens.
5. Remove stopwords using the fixed English stopword list.

The same `tokenize_text()` function is used for both document text and user query text, to ensure consistent normalization and reliable search matching.

#### Word Statistics

The tokenizer provides internal functions to calculate:
- Total token count after stopword removal.
- Number of unique words.
- Frequency of a specified word.
- A printed summary of word frequencies.

These statistics are implemented in `src/tokenizer.c`.

**Note:** The statistics functions are currently internal to the M2 implementation and are not declared in the shared `tokenizer.h` interface.

#### Testing

The tokenizer was tested using 18 test cases, covering:
- Uppercase and lowercase conversion.
- Punctuation handling.
- Whitespace, tabs and newlines.
- Empty and NULL input.
- Long words and numeric tokens.
- Stopword removal.
- Case-insensitive stopword filtering.
- Word frequency and unique word counting.

**Test result:**

```text
Passed: 18 / 18
Failed: 0 / 18
```

### M3 Inverted Index Linked List Module

**Branch:** `feature/inverted-index`
**File:** `src/inverted_index.c`

**Responsibilities:**
- Create an empty inverted index structure.
- Build the mapping between terms (words) and documents.
- Use linked lists to store posting lists.
- Insert document terms into the index.
- Look up the corresponding posting linked list by term.
- Record the term frequency inside each document.
- Free all dynamically allocated heap memory to avoid memory leaks.

**Important constraint:**
Every posting node must store `doc_id` and `term_frequency`.

### M4 Query Ranking Module

**Branch:** `feature/query-ranker`
**File:** `src/query_ranker.c`

**Responsibilities:**
- Accept the user query text.
- Call the tokenizer module to preprocess the query.
- Look up matched terms in the inverted index.
- Collect all documents that contain the query terms.
- Calculate the relevance score for each document.
- Sort results from highest score to lowest score.
- Define sorting logic for documents with equal scores.
- Return Top 5 / Top 10 search results.

**Scoring rule:**
Score = the sum of the term frequencies of each query term appearing in the document.

### M5 UI Menu & Report Export Module

**Branch:** `feature/ui-report`
**File:** `src/ui_report.c`

**Responsibilities:**
- Implement the console interactive menu.
- Read user menu input.
- Display search results.
- Show document collection and index statistics.
- Write search results into a TXT report file.
- Write index statistics into the report file.
- Handle invalid menu inputs.
