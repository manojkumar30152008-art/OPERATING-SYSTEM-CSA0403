#include <stdio.h>
int main() {
	int ps, np, pt[20], i, n, la, p, d;
	printf("Enter page size (bytes): ");
	scanf("%d", &ps);
	printf("Enter number of pages: ");
	scanf("%d", &np);
	printf("Enter frame number for each page: ");
	for (i = 0; i < np; i++) scanf("%d", &pt[i]);
	printf("Enter number of logical addresses: ");
	scanf("%d", &n);
	for (i = 0; i < n; i++) {
		printf("\nEnter logical address: ");
		scanf("%d", &la);
		p = la / ps;
		d = la % ps;
		if (p >= np) {
			printf("Page %d is invalid - address out of range\n", p);
			continue;
		}
		printf("Page = %d, Offset = %d, Frame = %d\n", p, d, pt[p]);
		printf("Physical address = %d x %d + %d = %d\n", pt[p], ps, d, pt[p] * ps + d);
	}
	return 0;
}