typedef double Weight;

typedef struct {
  int    *nnodes;        /* number of nodes */
  int    *nedges;        /* number of variables (edges) */
  int    *first;         /* first edge adjacent to node v */
  int    *head;          /* head of edge e */
  int    *tail;          /* tail of edge e */
  int    *nexth;         /* next edge for head node of edge e */
  int    *nextt;         /* next edge for tail node of edge e */
  Weight *weight;        /* objective function coeff. of edge e */
  double *xvalue;        /* LP value of edge e */
  int    *flag;          /* edge flag */
  int    *node_color;    /* true iff v is on the left shore in incumbent */
} Graph;

/* useful macros for manipulating the graph */

#define allocate_graph(g, n ,m)                                \
  (g).nnodes         = (int *)    malloc (sizeof (int));        \
  (g).nedges         = (int *)    malloc (sizeof (int));        \
  (g).first          = (int *)    malloc (n * sizeof (int));    \
  (g).head           = (int *)    malloc (m * sizeof (int));    \
  (g).tail           = (int *)    malloc (m * sizeof (int));    \
  (g).nexth          = (int *)    malloc (m * sizeof (int));    \
  (g).nextt          = (int *)    malloc (m * sizeof (int));    \
  (g).weight         = (Weight *) malloc (m * sizeof (Weight)); \
  (g).xvalue         = (double *) malloc (m * sizeof (double)); \
  (g).flag           = (int *)    malloc (m * sizeof (int));    \
  (g).node_color     = (int *)    malloc (n * sizeof (int));

#define free_graph(g)                \
  free ((char *) (g).nnodes);         \
  free ((char *) (g).nedges);         \
  free ((char *) (g).first);          \
  free ((char *) (g).head);           \
  free ((char *) (g).tail);           \
  free ((char *) (g).nexth);          \
  free ((char *) (g).nextt);          \
  free ((char *) (g).weight);         \
  free ((char *) (g).xvalue);         \
  free ((char *) (g).flag);           \
  free ((char *) (g).node_color);

#define init_graph(g,n)                        \
  { int i;                                      \
    for (i = 0; i < n; i++) (g).first[i] = -1;  \
    *(g).nnodes = n;                            \
    *(g).nedges = 0;                            \
  }

#define insert_edge(g,u,v,w)   \
  { int e;                      \
    e = (*(g).nedges);          \
    (g).head[e] = u;            \
    (g).tail[e] = v;            \
    (g).weight[e] = w;          \
    (g).nexth[e] = (g).first[u];\
    (g).first[u] = e;           \
    (g).nextt[e] = (g).first[v];\
    (g).first[v] = e;           \
    ++(*(g).nedges);            \
  }

#define for_neighbors(g,u,v,e)                                            \
  for (e = (g).first[u],                                                   \
       v = e >= 0 ? ((u == (g).head[e]) ? (g).tail[e] : (g).head[e]) : v;  \
       e >= 0;                                                             \
       e = ((u == (g).head[e]) ? (g).nexth[e] : (g).nextt[e]),             \
       v = e >= 0 ? ((u == (g).head[e]) ? (g).tail[e] : (g).head[e]) : v )

#define for_star(g,u,e) \
  for (e = (g).first[u]; \
       e >= 0;           \
       e = ((u == (g).head[e]) ? (g).nexth[e] : (g).nextt[e]))

#define for_edges(g,e)            \
  for (e = 0; e < *(g).nedges; e++)

#define for_pairs(g,t,h,e)                     \
  for (e = 0, t = (g).tail[e], h = (g).head[e]; \
  e < *(g).nedges;                              \
  e++) if (t = (g).tail[e], h = (g).head[e], 1) \

#define for_nodes(g,v) \
  for (v = 0; v < *(g).nnodes; v++)
