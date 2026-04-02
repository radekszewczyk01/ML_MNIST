#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <arpa/inet.h>


typedef struct {
    int fd;
    size_t size;
    uint8_t *data;
    uint8_t *images;
    uint32_t num_items;
    uint32_t rows;
    uint32_t cols;
} mnistdataset_t;


mnistdataset_t *mnistData_create(const char *filename) {
    struct stat st;
    mnistdataset_t *ds = malloc(sizeof(mnistdataset_t));
    uint32_t *header;

    ds->fd = open(filename, O_RDONLY);
    
    if (ds->fd) {
        perror("open");
        return NULL;
    }

    ds->size = st.st_size;

    ds->data = mmap(NULL, ds->size, PROT_READ, MAP_PRIVATE, ds->fd, 0);
    if (ds->data == MAP_FAILED) {
        perror("mmap");
        return NULL;
    }

    header = (uint32_t *)ds->data;
    ds->num_items = ntohl(header[1]);
    ds->rows = ntohl(header[2]);
    ds->cols = ntohl(header[3]);

    ds->images = ds->data + 16;

    return ds;
}


void mnistData_destroy(mnistdataset_t *ds)
{
    munmap(ds->data, ds->size);
    close(ds->fd);
    free(ds);
}


void process_batch(mnistdataset_t *ds, int batchIdx, int batchSize)
{
    uint32_t imgSize = ds->rows * ds->cols;
    
    uint8_t *batchPtr = ds->images + (batchIdx * batchSize * imgSize);

    printf("Przetwarzam: %d, %d\n", imgSize, batchIdx);
}


int main(int argc, char *argv[]) 
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <path to mnist file>\n", argv[0]);
        return -1;
    }

    mnistdataset_t *ds = mnistData_create(argv[1]);

    process_batch(ds, 1, 32);

    return 0;    
}
