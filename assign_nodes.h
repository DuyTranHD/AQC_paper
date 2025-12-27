//* This function returns the random values (+/-) for
// all nodes of a graph *//

double rand_double(); /* 0.0 to 1.0, unif. dist. */
int rand_int(int a, int b); /* a to b, inclusive */

int assign_nodes(Graph G, int n) {
   int i, a, b;
   srand((long)time(NULL)); /* initialize rand() */
   a = 0; b = 1;
   for (i = 0; i < n; i++){
       G.node_color[i] = rand_int(a,b);
   }
   return 0;
}

double rand_double() {
   return rand()/(double)RAND_MAX;
}

int rand_int(int a, int b) {
    int u;
    u = ((b - a + 1)*rand_double()) + a;
   return (int) 2*u - 1;
}
