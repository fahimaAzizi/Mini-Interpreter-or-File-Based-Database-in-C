
#include "database.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>

static int tests_run = 0;
static int tests_failed = 0;

#define CHECK(condition)                                      \
    do {                                                      \
        tests_run++;                                          \
        if (!(condition)) {                                   \
            tests_failed++;                                   \
            printf("FAILED: %s (line %d)\n",                  \
                   #condition, __LINE__);                     \
        }                                                     \
    } while (0)

/* Calculate a hash bucket for collision testing. */
static size_t test_hash_bucket(const char *key)
{
    uint32_t hash = 2166136261u;

    while (*key != '\0') {
        hash ^= (unsigned char)*key++;
        hash *= 16777619u;
    }

    return hash % INDEX_SIZE;
}

static void test_create_and_read(void)
{
    Database db;
    char value[MAX_VALUE_LENGTH];

    db_init(&db);

    CHECK(db_create(&db, "name", "Fahima") == DB_SUCCESS);
    CHECK(db.count == 1);

    CHECK(db_read(&db, "name", value, sizeof(value)) == DB_SUCCESS);
    CHECK(strcmp(value, "Fahima") == 0);
}

static void test_duplicate_and_missing_keys(void)
{
    Database db;
    char value[MAX_VALUE_LENGTH];

    db_init(&db);

    CHECK(db_create(&db, "name", "Fahima") == DB_SUCCESS);

    CHECK(db_create(&db, "name", "Another") ==
          DB_ERROR_DUPLICATE_KEY);

    CHECK(db_read(&db, "missing", value, sizeof(value)) ==
          DB_ERROR_NOT_FOUND);

    CHECK(db_update(&db, "missing", "value") ==
          DB_ERROR_NOT_FOUND);

    CHECK(db_delete(&db, "missing") == DB_ERROR_NOT_FOUND);
    CHECK(db.count == 1);
}

static void test_update_and_delete(void)
{
    Database db;
    char value[MAX_VALUE_LENGTH];

    db_init(&db);

    CHECK(db_create(&db, "language", "C") == DB_SUCCESS);
    CHECK(db_update(&db, "language", "C11") == DB_SUCCESS);

    CHECK(db_read(&db, "language", value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "C11") == 0);

    CHECK(db_delete(&db, "language") == DB_SUCCESS);
    CHECK(db.count == 0);

    CHECK(db_read(&db, "language", value, sizeof(value)) ==
          DB_ERROR_NOT_FOUND);
}

static void test_invalid_inputs(void)
{
    Database db;

    db_init(&db);

    CHECK(db_create(&db, "", "value") == DB_ERROR_INVALID_INPUT);
    CHECK(db_create(&db, "key", "") == DB_ERROR_INVALID_INPUT);
    CHECK(db_create(&db, "bad\tkey", "value") ==
          DB_ERROR_INVALID_INPUT);
    CHECK(db_create(&db, "key", "bad\nvalue") ==
          DB_ERROR_INVALID_INPUT);
    CHECK(db_create(&db, NULL, "value") == DB_ERROR_INVALID_INPUT);
    CHECK(db_create(&db, "key", NULL) == DB_ERROR_INVALID_INPUT);

    CHECK(db.count == 0);
}

static void test_database_capacity(void)
{
    Database db;
    char key[MAX_KEY_LENGTH];

    db_init(&db);

    for (int i = 0; i < MAX_RECORDS; i++) {
        snprintf(key, sizeof(key), "key_%d", i);
        CHECK(db_create(&db, key, "value") == DB_SUCCESS);
    }

    CHECK(db.count == MAX_RECORDS);
    CHECK(db_create(&db, "extra", "value") == DB_ERROR_FULL);
}

static void test_small_output_buffer(void)
{
    Database db;
    char small_buffer[2];

    db_init(&db);

    CHECK(db_create(&db, "name", "Fahima") == DB_SUCCESS);

    CHECK(db_read(&db, "name", small_buffer,
                  sizeof(small_buffer)) ==
          DB_ERROR_BUFFER_TOO_SMALL);
}

static void test_hash_collisions(void)
{
    Database db;
    char first_keys[INDEX_SIZE][MAX_KEY_LENGTH] = {{0}};
    int bucket_used[INDEX_SIZE] = {0};

    char first_key[MAX_KEY_LENGTH] = "";
    char second_key[MAX_KEY_LENGTH] = "";
    int collision_found = 0;

    db_init(&db);

    for (int i = 0; i < 10000; i++) {
        char candidate[MAX_KEY_LENGTH];

        snprintf(candidate, sizeof(candidate), "collision_%d", i);

        size_t bucket = test_hash_bucket(candidate);

        if (bucket_used[bucket]) {
            strcpy(first_key, first_keys[bucket]);
            strcpy(second_key, candidate);
            collision_found = 1;
            break;
        }

        bucket_used[bucket] = 1;
        strcpy(first_keys[bucket], candidate);
    }

    CHECK(collision_found);

    if (!collision_found) {
        return;
    }

    CHECK(db_create(&db, first_key, "first") == DB_SUCCESS);
    CHECK(db_create(&db, second_key, "second") == DB_SUCCESS);

    char value[MAX_VALUE_LENGTH];

    CHECK(db_read(&db, second_key, value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "second") == 0);

    CHECK(db_delete(&db, first_key) == DB_SUCCESS);

    CHECK(db_read(&db, second_key, value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "second") == 0);
}

static void test_save_and_load(void)
{
    Database original;
    Database loaded;
    char value[MAX_VALUE_LENGTH];

    const char *filename = "test_database.dat";

    db_init(&original);
    db_init(&loaded);

    CHECK(db_create(&original, "name", "Fahima") == DB_SUCCESS);
    CHECK(db_create(&original, "language", "C11") == DB_SUCCESS);

    CHECK(db_save(&original, filename) == DB_SUCCESS);
    CHECK(db_load(&loaded, filename) == DB_SUCCESS);

    CHECK(loaded.count == 2);

    CHECK(db_read(&loaded, "name", value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "Fahima") == 0);

    CHECK(db_read(&loaded, "language", value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "C11") == 0);

    remove(filename);
}

static void test_corrupted_file(void)
{
    Database db;
    char value[MAX_VALUE_LENGTH];

    const char *filename = "test_corrupted_database.dat";

    db_init(&db);

    CHECK(db_create(&db, "safe", "data") == DB_SUCCESS);

    FILE *file = fopen(filename, "w");

    CHECK(file != NULL);

    if (file == NULL) {
        return;
    }

    CHECK(fputs("this is not a valid database record\n", file) >= 0);
    CHECK(fclose(file) == 0);

    CHECK(db_load(&db, filename) == DB_ERROR_CORRUPTED_FILE);

    CHECK(db.count == 1);

    CHECK(db_read(&db, "safe", value, sizeof(value)) == DB_SUCCESS);
    CHECK(strcmp(value, "data") == 0);

    remove(filename);
}

static void test_transaction_rollback(void)
{
    Database db;
    char value[MAX_VALUE_LENGTH];

    db_init(&db);

    CHECK(db_create(&db, "language", "C") == DB_SUCCESS);
    CHECK(db_create(&db, "editor", "VSCode") == DB_SUCCESS);

    CHECK(db_transaction_begin(&db) == DB_SUCCESS);

    CHECK(db.transaction_active == 1);

    CHECK(db_transaction_begin(&db) ==
          DB_ERROR_TRANSACTION_ACTIVE);

    CHECK(db_update(&db, "language", "C11") == DB_SUCCESS);
    CHECK(db_delete(&db, "editor") == DB_SUCCESS);
    CHECK(db_create(&db, "new_key", "new_value") == DB_SUCCESS);

    CHECK(db_transaction_rollback(&db) == DB_SUCCESS);

    CHECK(db.transaction_active == 0);
    CHECK(db.count == 2);

    CHECK(db_read(&db, "language", value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "C") == 0);

    CHECK(db_read(&db, "editor", value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "VSCode") == 0);

    CHECK(db_read(&db, "new_key", value, sizeof(value)) ==
          DB_ERROR_NOT_FOUND);

    CHECK(db_transaction_rollback(&db) ==
          DB_ERROR_NO_TRANSACTION);
}

static void test_transaction_commit(void)
{
    Database db;
    Database loaded;
    char value[MAX_VALUE_LENGTH];

    const char *filename = "test_transaction.dat";

    db_init(&db);
    db_init(&loaded);

    CHECK(db_create(&db, "language", "C") == DB_SUCCESS);

    CHECK(db_transaction_begin(&db) == DB_SUCCESS);

    CHECK(db_update(&db, "language", "C11") == DB_SUCCESS);
    CHECK(db_create(&db, "database", "F6") == DB_SUCCESS);

    CHECK(db_transaction_commit(&db, filename) == DB_SUCCESS);

    CHECK(db.transaction_active == 0);

    CHECK(db_load(&loaded, filename) == DB_SUCCESS);

    CHECK(loaded.count == 2);

    CHECK(db_read(&loaded, "language", value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "C11") == 0);

    CHECK(db_read(&loaded, "database", value, sizeof(value)) ==
          DB_SUCCESS);
    CHECK(strcmp(value, "F6") == 0);

    CHECK(db_transaction_commit(&db, filename) ==
          DB_ERROR_NO_TRANSACTION);

    remove(filename);
}

int main(void)
{
    printf("Running database tests...\n\n");

    test_create_and_read();
    test_duplicate_and_missing_keys();
    test_update_and_delete();
    test_invalid_inputs();
    test_database_capacity();
    test_small_output_buffer();
    test_hash_collisions();
    test_save_and_load();
    test_corrupted_file();
    test_transaction_rollback();
    test_transaction_commit();

    printf("\nTests run: %d\n", tests_run);
    printf("Tests failed: %d\n", tests_failed);

    if (tests_failed == 0) {
        printf("\nAll database tests passed!\n");
        return 0;
    }

    printf("\nSome database tests failed.\n");
    return 1;
}
