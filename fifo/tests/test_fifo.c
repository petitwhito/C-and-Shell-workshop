#include <stddef.h>
#include <stdio.h>

#include "../fifo.h"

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

/* Head value, or a sentinel when the queue is empty (never dereferences). */
static int head_or(struct fifo *fifo, int fallback)
{
    if (!fifo || fifo_size(fifo) == 0 || !fifo->head)
        return fallback;
    return fifo_head(fifo);
}

int main(void)
{
    struct fifo *fifo = fifo_init();

    CHECK(fifo != NULL, "fifo_init returns a queue");
    if (!fifo)
        return 1;
    CHECK(fifo_size(fifo) == 0, "new queue is empty");

    /* Three pushes must come back in FIFO order: 1, 2, 3. */
    fifo_push(fifo, 1);
    fifo_push(fifo, 2);
    fifo_push(fifo, 3);
    CHECK(fifo_size(fifo) == 3, "size is 3 after three pushes");
    CHECK(head_or(fifo, -1) == 1, "head is 1");
    fifo_pop(fifo);
    CHECK(head_or(fifo, -1) == 2, "head is 2 after one pop");
    fifo_pop(fifo);
    CHECK(head_or(fifo, -1) == 3, "head is 3 after two pops");
    fifo_pop(fifo);
    CHECK(fifo_size(fifo) == 0, "size is 0 after draining");
    CHECK(fifo->head == NULL && fifo->tail == NULL,
          "head and tail are NULL after draining");

    /* Push, push, pop, push: the second push must not write through the
       node freed by the pop. */
    fifo_push(fifo, 10);
    fifo_push(fifo, 20);
    fifo_pop(fifo);
    fifo_push(fifo, 30);
    CHECK(fifo_size(fifo) == 2, "size is 2 after push/push/pop/push");
    CHECK(head_or(fifo, -1) == 20, "head is 20");
    fifo_pop(fifo);
    CHECK(head_or(fifo, -1) == 30, "head is 30");
    fifo_pop(fifo);
    CHECK(fifo_size(fifo) == 0, "size is 0 after second drain");

    /* Longer run: order is preserved for every element. */
    for (int i = 0; i < 50; i++)
        fifo_push(fifo, i);
    CHECK(fifo_size(fifo) == 50, "size is 50 after 50 pushes");
    for (int i = 0; i < 50; i++)
    {
        CHECK(head_or(fifo, -1) == i, "elements drain in FIFO order");
        fifo_pop(fifo);
    }
    CHECK(fifo_size(fifo) == 0, "size is 0 after draining 50 elements");

    /* Popping an empty queue is a no-op, and the queue stays usable. */
    fifo_pop(fifo);
    CHECK(fifo_size(fifo) == 0, "pop on empty queue keeps size 0");
    fifo_push(fifo, 7);
    CHECK(head_or(fifo, -1) == 7, "queue usable after empty pop");
    fifo_clear(fifo);
    CHECK(fifo_size(fifo) == 0 && fifo->head == NULL && fifo->tail == NULL,
          "fifo_clear empties the queue");

    fifo_destroy(fifo);
    fifo_push(NULL, 1);
    CHECK(1, "fifo_push(NULL, ...) is a no-op");

    if (failures)
    {
        printf("test_fifo: %d/%d checks failed\n", failures, checks);
        return 1;
    }
    printf("test_fifo: OK (%d checks)\n", checks);
    return 0;
}
