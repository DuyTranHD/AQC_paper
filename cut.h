//this function returns the weight of a cut for a graph

int cut(Graph G, int m)
{
  int out, k;
  out = 0;
  for (k = 0; k < m; k++) {
    if (G.node_color[G.head[k]]*G.node_color[G.tail[k]] == -1) {
        out = out + G.weight[k];
    }
  }
  return out;
}
