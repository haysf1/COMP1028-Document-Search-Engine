#ifndef UI_REPORT_H
#define UI_REPORT_H

#include "common.h"
#include "loader.h"
#include "inverted_index.h"
#include "query_ranker.h"

/*
 * UI and report module (Member E).
 * Console menu that ties all modules together, and writes report.txt.
 */

/* Start the interactive menu loop. */
void run_menu(InvertedIndex *index, DocumentList *docs);

/*
 * Write document stats, index stats and the last result set to a file.
 * Returns 0 on success, -1 on failure.
 */
int save_report(const DocumentList *docs, const InvertedIndex *index,
                 const ResultSet *last_results, const char *path);

#endif
