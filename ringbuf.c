#include <stdio.h>
#include <stdint.h>

#define RINGBUF_CAPACITY 8u
#define RINGBUF_MASK     (RINGBUF_CAPACITY - 1u)

typedef enum
{
    RINGBUF_OK = 0,
    RINGBUF_ERROR_FULL = -1,
    RINGBUF_ERROR_EMPTY = -2
} ringbuf_status_t;

typedef struct
{
    uint8_t data[RINGBUF_CAPACITY];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} ringbuf_t;

static void ringbuf_init(ringbuf_t *rb)
{
    rb->head = 0u;
    rb->tail = 0u;
    rb->count = 0u;
}

static uint8_t ringbuf_is_full(const ringbuf_t *rb)
{
    return (rb->count == RINGBUF_CAPACITY);
}

static uint8_t ringbuf_is_empty(const ringbuf_t *rb)
{
    return (rb->count == 0u);
}

static uint8_t ringbuf_count(const ringbuf_t *rb)
{
    return rb->count;
}

static ringbuf_status_t ringbuf_write(ringbuf_t *rb, uint8_t value)
{
    if (ringbuf_is_full(rb) != 0u)
    {
        return RINGBUF_ERROR_FULL;
    }

    rb->data[rb->head] = value;
    rb->head = (uint8_t)((rb->head + 1u) & RINGBUF_MASK);
    rb->count++;

    return RINGBUF_OK;
}

static ringbuf_status_t ringbuf_read(ringbuf_t *rb, uint8_t *value)
{
    if (ringbuf_is_empty(rb) != 0u)
    {
        return RINGBUF_ERROR_EMPTY;
    }

    *value = rb->data[rb->tail];
    rb->tail = (uint8_t)((rb->tail + 1u) & RINGBUF_MASK);
    rb->count--;

    return RINGBUF_OK;
}

static void print_write_result(uint8_t value, ringbuf_status_t status, const ringbuf_t *rb)
{
    if (status == RINGBUF_OK)
    {
        printf("[WRITE] 0x%02X -> OK (count=%u)", value, (unsigned)ringbuf_count(rb));
        if (ringbuf_is_full(rb) != 0u)
        {
            printf(" FULL");
        }
        printf("\n");
    }
    else
    {
        printf("[WRITE] 0x%02X -> FAIL (buffer full)\n", value);
    }
}

static void print_read_result(ringbuf_status_t status, uint8_t value, const ringbuf_t *rb)
{
    if (status == RINGBUF_OK)
    {
        printf("[READ] -> 0x%02X (count=%u)\n", value, (unsigned)ringbuf_count(rb));
    }
    else
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }
}

int main(void)
{
    ringbuf_t rb;
    uint8_t value;
    uint8_t i;
    uint8_t write_data1[RINGBUF_CAPACITY] = {0x41u, 0x42u, 0x43u, 0x44u, 0x45u, 0x46u, 0x47u, 0x48u};
    uint8_t write_data2[3u] = {0x49u, 0x4Au, 0x4Bu};

    ringbuf_init(&rb);

    for (i = 0u; i < RINGBUF_CAPACITY; i++)
    {
        print_write_result(write_data1[i], ringbuf_write(&rb, write_data1[i]), &rb);
    }

    if (ringbuf_is_full(&rb) != 0u)
    {
        printf("FULL\n");
    }

    print_write_result(0x99u, ringbuf_write(&rb, 0x99u), &rb);

    for (i = 0u; i < 3u; i++)
    {
        if (ringbuf_read(&rb, &value) == RINGBUF_OK)
        {
            print_read_result(RINGBUF_OK, value, &rb);
        }
    }

    for (i = 0u; i < 3u; i++)
    {
        print_write_result(write_data2[i], ringbuf_write(&rb, write_data2[i]), &rb);
    }

    for (i = 0u; i < RINGBUF_CAPACITY; i++)
    {
        if (ringbuf_read(&rb, &value) == RINGBUF_OK)
        {
            print_read_result(RINGBUF_OK, value, &rb);
        }
    }

    if (ringbuf_is_empty(&rb) != 0u)
    {
        printf("EMPTY\n");
    }

    print_read_result(ringbuf_read(&rb, &value), value, &rb);

    return 0;
}