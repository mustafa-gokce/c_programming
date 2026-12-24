#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LEN 128

typedef struct
{
	const char *path;
	int col;
} Opts;

static void usage(const char *prog)
{
	fprintf(stderr, "usage: %s FILE COLUMN\n", prog);
}

// column k of s, NULL if there is none
static char *field(char *s, int k)
{
	char *p;

	do {
		while (*s == ' ')
			s++;
		p = s;
		while (*s && *s != ' ')
			s++;
	} while (--k > 0);

	if (p == s)
		return NULL;
	*s = '\0';
	return p;
}

int main(int argc, char **argv)
{
	Opts o = {NULL, 0};
	FILE *fp;
	char *buf, *p;
	int rc = 1;

	if (argc != 3 || sscanf(argv[2], "%d", &o.col) != 1 || o.col < 1) {
		usage(argv[0]);
		return 1;
	}
	o.path = argv[1];

	fp = fopen(o.path, "r");
	if (!fp) {
		fprintf(stderr, "cannot read %s\n", o.path);
		goto out;
	}
	buf = malloc(LEN);
	if (!buf) {
		fprintf(stderr, "out of memory\n");
		goto shut;
	}

	while (fgets(buf, LEN, fp)) {
		if (buf[0] == '#')
			continue;
		p = strchr(buf, '\n');
		if (p)
			*p = '\0';
		const char *c = field(buf, o.col);
		printf("%s\n", c ? c : "-");
	}
	rc = 0;

	free(buf);
shut:
	fclose(fp);
out:
	return rc;
}
