#include <stdio.h>
int main() {
	int ns, base[10], limit[10], n, s, d, i;
	printf("Enter number of segments: ");
	scanf("%d", &ns);
	for (i = 0; i < ns; i++) {
		printf("Enter base and limit of segment %d: ", i);
		scanf("%d %d", &base[i], &limit[i]);
	}
	printf("\nSEGMENT TABLE\nSeg\tBase\tLimit\n");
	for (i = 0; i < ns; i++) printf("%d\t%d\t%d\n", i, base[i], limit[i]);
	printf("\nEnter number of logical addresses: ");
	scanf("%d", &n);
	for (i = 0; i < n; i++) {
		printf("Enter segment number and offset: ");
		scanf("%d %d", &s, &d);
		if (s >= ns)             printf("  Invalid segment number\n");
		else if (d >= limit[s])             printf("  TRAP: offset %d exceeds limit %d of segment %d\n", d, limit[s], s);
		else             printf("  Physical address = %d + %d = %d\n", base[s], d, base[s] + d);
	}
	return 0;
}