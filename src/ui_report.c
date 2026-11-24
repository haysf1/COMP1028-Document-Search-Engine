#include "ui_report.h"

void run_menu(InvertedIndex *index, DocumentList *docs)
{
    /* TODO: implement interactive console menu in feature‑ui‑report branch
     * coursework required menu options:
     * Load collection, Build index, Show stats, Search, Save report, Exit
     */
    (void) index;
    (void) docs;
}

int save_report(const DocumentList *docs, const InvertedIndex *index,
                const ResultSet *last_results, const char *path)
{
    /* TODO: write statistics and search result into report file
     * return 0 success; -1 file open/write fail
     */
    (void) docs;
    (void) index;
    (void) last_results;
    (void) path;
    return -1;
}
