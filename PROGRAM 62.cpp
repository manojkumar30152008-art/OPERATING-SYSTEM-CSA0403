#include <stdio.h>
int main() {
	int ps, nf, free_fr[20], np, nl, i, p, k = 0, la, frame[20], valid[20] = {0};
	printf("Enter page size: ");
	scanf("%d", &ps);
	printf("Enter number of free frames: ");
	scanf("%d", &nf);
	printf("Enter free frame numbers: ");
	for (i = 0; i < nf; i++) scanf("%d", &free_fr[i]);
	printf("Enter number of pages in the process: ");
	scanf("%d", &np);
	printf("Enter number of pages to load: ");
	scanf("%d", &nl);
	printf("Enter page numbers to load: ");
	for (i = 0; i < nl; i++) {
		scanf("%d", &p);
		if (k < nf) {
			frame[p] = free_fr[k++];
			valid[p] = 1;
		}
	}
	printf("\nPAGE TABLE\nPage\tFrame\tValid\n");
	for (i = 0; i < np; i++) {
		if (valid[i]) printf("%d\t%d\t1\n", i, frame[i]);
		else          printf("%d\t-\t0\n", i);
	}
	printf("\nEnter logical addresses (-1 to stop):\n");
	while (scanf("%d", &la) == 1 && la != -1) {
		p = la / ps;
		if (p >= np)             printf("%d -> invalid page %d (trap)\n", la, p);
		else if (!valid[p])             printf("%d -> page %d not in memory: PAGE FAULT\n", la, p);
		else             printf("%d -> page %d, offset %d -> physical %d\n", la, p, la % ps, frame[p] * ps + la % ps);
		    }     
			return 0;
			 } 