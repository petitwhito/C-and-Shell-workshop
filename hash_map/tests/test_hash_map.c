#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "../hash_map.h"

static int checks;
static int failures;

#define CHECK(cond, msg)                                                       \
    do                                                                         \
    {                                                                          \
        checks++;                                                              \
        if (!(cond))                                                           \
        {                                                                      \
            failures++;                                                        \
            printf("FAIL %s (line %d)\n", msg, __LINE__);                       \
            fflush(stdout);                                                    \
        }                                                                      \
    } while (0)

static int value_is(const struct hash_map *map, const char *key,
                    const char *want)
{
    const char *got = hash_map_get(map, key);

    if (!want)
        return got == NULL;
    return got && strcmp(got, want) == 0;
}

int main(void)
{
    bool updated = true;
    struct hash_map *map = hash_map_init(10);

    CHECK(map != NULL, "hash_map_init(10) returns a map");
    if (!map)
        return 1;

    /* "ab" and "ba" collide: hash() sums the characters, so both land in
       the same bucket, "ba" in front of "ab" after the second insert. */
    CHECK(hash("ab") == hash("ba"), "\"ab\" and \"ba\" collide");

    CHECK(hash_map_insert(map, "ab", (char *)"one", &updated),
          "insert ab=one succeeds");
    CHECK(updated == false, "insert ab is not an update");
    CHECK(value_is(map, "ab", "one"), "get ab is one");

    CHECK(hash_map_insert(map, "ba", (char *)"two", &updated),
          "insert ba=two succeeds");
    CHECK(updated == false, "insert ba is not an update");
    CHECK(value_is(map, "ba", "two"), "get ba is two");
    CHECK(value_is(map, "ab", "one"), "get ab still one after collision");

    /* Re-inserting a key that is not at the head of its bucket must update
       the existing pair, not prepend a duplicate. */
    CHECK(hash_map_insert(map, "ab", (char *)"three", &updated),
          "re-insert ab=three succeeds");
    CHECK(updated == true, "re-insert ab reports an update");
    CHECK(value_is(map, "ab", "three"), "get ab is three");
    CHECK(value_is(map, "ba", "two"), "get ba still two");

    CHECK(hash_map_insert(map, "ba", (char *)"four", &updated),
          "re-insert ba=four succeeds");
    CHECK(updated == true, "re-insert ba reports an update");
    CHECK(value_is(map, "ba", "four"), "get ba is four");

    /* Removing a key must remove it for good: no stale duplicate may
       resurface with its old value. */
    CHECK(hash_map_remove(map, "ab") == true, "remove ab succeeds");
    CHECK(value_is(map, "ab", NULL), "get ab is NULL after remove");
    CHECK(value_is(map, "ba", "four"), "get ba still four after remove ab");
    CHECK(hash_map_remove(map, "ba") == true, "remove ba succeeds");
    CHECK(value_is(map, "ba", NULL), "get ba is NULL after remove");
    CHECK(hash_map_remove(map, "ab") == false,
          "removing an absent key returns false");

    /* updated may be NULL. */
    CHECK(hash_map_insert(map, "solo", (char *)"x", NULL),
          "insert with updated=NULL succeeds");
    CHECK(value_is(map, "solo", "x"), "get solo is x");
    CHECK(hash_map_remove(map, "solo") == true, "remove solo succeeds");

    /* Many colliding keys: insert, update in place, read back, remove. */
    {
        static char keys[26][2];
        static char values[26][8];
        int i;

        for (i = 0; i < 26; i++)
        {
            keys[i][0] = (char)('a' + i);
            keys[i][1] = '\0';
            snprintf(values[i], sizeof(values[i]), "v%d", i);
            CHECK(hash_map_insert(map, keys[i], values[i], &updated),
                  "bulk insert succeeds");
            CHECK(updated == false, "bulk insert is not an update");
        }
        for (i = 0; i < 26; i++)
        {
            CHECK(hash_map_insert(map, keys[i], (char *)"new", &updated),
                  "bulk re-insert succeeds");
            CHECK(updated == true, "bulk re-insert reports an update");
        }
        for (i = 0; i < 26; i++)
            CHECK(value_is(map, keys[i], "new"), "bulk get returns new");
        for (i = 0; i < 26; i++)
        {
            CHECK(hash_map_remove(map, keys[i]) == true,
                  "bulk remove succeeds");
            CHECK(value_is(map, keys[i], NULL),
                  "bulk get is NULL after remove");
        }
    }

    /* NULL guards (last: the original dereferences a NULL key). */
    CHECK(hash_map_insert(map, NULL, (char *)"x", &updated) == false,
          "insert NULL key returns false");
    CHECK(hash_map_get(map, NULL) == NULL, "get NULL key returns NULL");
    CHECK(hash_map_remove(map, NULL) == false,
          "remove NULL key returns false");
    CHECK(hash_map_insert(NULL, "ab", (char *)"x", &updated) == false,
          "insert into NULL map returns false");
    CHECK(hash_map_get(NULL, "ab") == NULL, "get from NULL map is NULL");
    CHECK(hash_map_remove(NULL, "ab") == false,
          "remove from NULL map returns false");

    hash_map_free(map);
    hash_map_free(NULL);

    if (failures)
    {
        printf("test_hash_map: %d failure(s) out of %d checks\n", failures,
               checks);
        return 1;
    }
    printf("test_hash_map: OK (%d checks)\n", checks);
    return 0;
}
