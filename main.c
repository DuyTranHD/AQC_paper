#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#include "graphs.h"
#include "cut.h"
#include "assign_nodes.h"
#include "inducedsubgraph.h"
#include "inducedsubgraph_zigzac.h"
#include "reassign_nodes.h"
#include "move_induced_r.h"
#include "move_induced_d.h"

int main ( )
{
  clock_t start, end;
  double time_used;
  start = clock();
  Weight w;
  int n, m, k, fr, to;
  Graph G;
  Graph H; //H will be used to store induced subgraph
  
  //insert graphs
  if (!scanf("%d %d", &n, &m)) goto BAD_INPUT;
  allocate_graph (G, n, m);
  allocate_graph (H, n, m);
  init_graph (G, n);
  init_graph (H, n);

  for (k = 0; k < m; k++) {
    if (!scanf("%d %d %lf", &fr, &to, &w)) {
      printf ("Unexpected end of file!\n");
      goto BAD_INPUT;
    }
    insert_edge(G, fr - 1, to - 1, w);
  }

  for (k = 0; k < m; k++) {
    if (!scanf("%d %d %lf", &fr, &to, &w)) {
      printf ("Unexpected end of file!\n");
      goto BAD_INPUT;
    }
    insert_edge(H, fr - 1, to - 1, w);
  }

 //asign the random values (+/-) for all of nodes
  assign_nodes(G,n);

 //weight of cut
  int res0 = cut(G,m);

    //call induced subgraph (or induced subgraph_zigzac)
    double a = sqrt(n);
    int b;
    b = a;
    //inducedsubgraph(H,G,n,m,b);
    inducedsubgraph_zigzac(H,G,n,m,b);
    /*for (k = 0; k < n; k++){
      printf("Node %d sign/color %d\n", k+1, H.node_color[k]);
    }
    for (k = 0; k < n; k++){
      printf("Node %d sign/color %d\n", k+1, G.node_color[k]);
      }
    for (k = 0; k < m; k++){
      printf("Edge %d weight %lf\n", k+1, H.weight[k]);
      }*/
    
    //improve the cut by the induced subgraph
    reassign_nodes(H,G,n,m);
    /*for (k = 0; k < n; k++){
      printf("Node %d sign/color %d\n", k+1, H.node_color[k]);
    }
    for (k = 0; k < n; k++){
      printf("Node %d sign/color %d\n", k+1, G.node_color[k]);
      }*/
    int resis = cut(G,m);
    //printf ("Weight of cut %d \n",res1);

    /*move_induced_d(H,G,n,m,b);
    for (k = 0; k < n; k++){
      printf("Node %d sign/color %d\n", k+1, H.node_color[k]);
      }*/
    
    int resr[23], resd[23];
    //2n for comb, 2n+3 for zigzac

    for (k = 0; k < 23; k++){
      move_induced_d(H,G,n,m,b);
      reassign_nodes(H,G,n,m);
      resd[k] = cut(G,m);
      }

    for (k = 0; k < 23; k++){
      move_induced_r(H,G,n,m,b);
      reassign_nodes(H,G,n,m);
      resr[k] = cut(G,m);
    }

    free_graph (G);

 BAD_INPUT:
  abort;
  end = clock();
  time_used = ((double) (end - start))/CLOCKS_PER_SEC;
  
  printf ("%d %d ", res0, resis);
  
  for (k = 0; k < 23; k++){
    printf ("%d ", resd[k]);
    }
  for (k = 0; k < 23; k++){
    printf ("%d ", resr[k]);
  }
  printf ("%lf ", time_used);
  printf ("\n");
}
