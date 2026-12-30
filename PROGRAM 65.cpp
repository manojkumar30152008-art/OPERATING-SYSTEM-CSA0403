#include <stdio.h>
int main() {
	int ps, ns, npages[5], pt[5][10], i, j, n, s, off, p, d;
	printf("Enter page size: ");
	scanf("%d", &ps);
	printf("Enter number of segments: ");
	scanf("%d", &ns);
	for (i = 0; i < ns; i++) {
		printf("Enter number of pages in segment %d: ", i);
		scanf("%d", &npages[i]);
		printf("Enter frames of segment %d: ", i);
		for (j = 0; j < npages[i]; j++) scanf("%d", &pt[i][j]);
	}
	printf("\nEnter number of logical addresses: ");
	scanf("%d", &n);
	for (i = 0; i < n; i++) {
		printf("Enter segment number and offset: ");
		scanf("%d %d", &s, &off);
		if (s >= ns || off >= npages[s] * ps) {
			printf("  TRAP: invalid address\n");
			continue;
		}
		p = off / ps;
		d = off % ps;
		printf("  Segment %d -> page %d, offset %d -> frame %d -> physical address %d\n",                s, p, d, pt[s][p], pt[s][p] * ps + d);
	}
	return 0;
}