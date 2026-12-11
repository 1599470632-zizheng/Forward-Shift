#include <stdio.h>
#include "engine_types.h"
#include "index.h"
#include "loader.h"
#include "search.h"

static void clear_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int main(void) {
    SearchEngine engine;
    init_engine(&engine);

    printf("=== Document Search Engine ===\n");
    printf("Loading documents.txt...\n");
    if (!load_collection(&engine, "documents.txt")) {
        printf("Failed to load documents.txt\n");
        free_engine(&engine);
        return 1;
    }
    printf("Loaded %d docs, %d unique terms.\n", engine.document_count, engine.unique_terms);

    int choice = 0;
    while (1) {
        printf("\n1. Search\n");
        printf("2. Statistics\n");
        printf("3. View document\n");
        printf("4. Save statistics\n");
        printf("5. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            printf("Enter 1-5.\n");
            continue;
        }
        clear_stdin();

        if (choice == 1) {
            perform_search(&engine);
        } else if (choice == 2) {
            show_statistics(&engine);
        } else if (choice == 3) {
            view_document(&engine);
        } else if (choice == 4) {
            save_statistics(&engine);
        } else if (choice == 5) {
            printf("Bye.\n");
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    free_engine(&engine);
    return 0;
}
