#include "loader.h"

DocumentList *load_documents(const char *dir_path)
{
    /* TODO: implement in feature‑loader branch */
    (void) dir_path;
    return NULL;
}

void free_document_list(DocumentList *list)
{
    /* TODO: implement in feature‑loader branch
     * free each filename, each text, inner docs array, then outer DocumentList struct
     * safe for NULL input
     */
    if (list == NULL)
    {
        return;
    }
    (void) list;
}
