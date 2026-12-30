#include <stdio.h>
int main() {
	int np, pt[20], tsize, n, ref, i, j, hits = 0, next = 0, count = 0;
	int tlb_page[10], tlb_frame[10];
	float tt, mt, h, eat;
	printf("Enter number of pages: ");
	scanf("%d", &np);
	printf("Enter frame for each page: ");
	for (i = 0; i < np; i++) scanf("%d", &pt[i]);
	printf("Enter TLB size: ");
	scanf("%d", &tsize);
	printf("Enter TLB access time and memory access time (ns): ");
	scanf("%f %f", &tt, &mt);
	printf("Enter number of page references: ");
	scanf("%d", &n);
	printf("Enter page references: ");
	for (i = 0; i < n; i++) {
		scanf("%d", &ref);
		for (j = 0; j < count; j++)             if (tlb_page[j] == ref) break;
		if (j < count) {
			hits++;
			printf("Page %d: TLB HIT  -> frame %d\n", ref, tlb_frame[j]);
		} else {
			printf("Page %d: TLB MISS -> frame %d from page table\n", ref, pt[ref]);
			if (count < tsize) j = count++;
			else {
				j = next;
				next = (next + 1) % tsize;
			}
			tlb_page[j] = ref;
			tlb_frame[j] = pt[ref];
		}
	}
	h = (float)hits / n;
	eat = h * (tt + mt) + (1 - h) * (tt + 2 * mt);
	printf("\nHits = %d, Misses = %d, Hit ratio = %.2f\n", hits, n - hits, h);
	printf("Effective access time = %.2f ns\n", eat); 
	return 0;
}