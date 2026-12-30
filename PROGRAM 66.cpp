#include <stdio.h>
int main() {
	int nf, n, ref[30], frame[10], i, j, k, faults = 0, next = 0, used = 0, found;
	printf("Enter number of frames: ");
	scanf("%d", &nf);
	printf("Enter length of reference string: ");
	scanf("%d", &n);
	printf("Enter reference string: ");
	for (i = 0; i < n; i++) scanf("%d", &ref[i]);
	for (i = 0; i < n; i++) {
		found = 0;
		for (j = 0; j < used; j++)             if (frame[j] == ref[i]) found = 1;
		if (found) {
			printf("Page %d: valid bit = 1, access memory directly\n", ref[i]);
			continue;
		}
		faults++;
		printf("Page %d: valid bit = 0 -> PAGE FAULT, trap to OS\n", ref[i]);
		if (used < nf) {
			k = used++;
			printf("   free frame %d found\n", k);
		} else {
			k = next;
			next = (next + 1) % nf;
			printf("   no free frame, replace page %d in frame %d\n", frame[k], k);
		}
		frame[k] = ref[i];
		printf("   page %d read from disk into frame %d, page table updated, instruction restarted\n", ref[i], k);
		printf("   Frames: ");
		for (j = 0; j < used; j++) printf("%d ", frame[j]);
		printf("\n");
	}
	printf("\nTotal page faults = %d, Page fault rate = %.2f\n", faults, (float)faults / n);
	  return 0; 
	  }  