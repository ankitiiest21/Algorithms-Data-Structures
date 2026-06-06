#include<iostream>
#include<bits/stdc++.h> 

using namespace std;

int n, LOG;
vector<vector<int>> edges;
vector<vector<int>> up;
vector<int> depth;

/* DFS to calculate depths and immediate parents.
   up[u][j] = stores the 2^j parent of u.
   up[u][j] = up[up[u][j-1]][j-1] => take 2^(j-1) steps to reach an intermediate
                                    node and then take 2^(j-1) steps to reach parent
                                    at 2^j
*/
void dfs(int node, int parent, int d){
  depth[node] = d;
  up[node][0] = parent;
    
  //Fill the binary lifting table for this node
  for(int j=1;j<LOG;++j){
    if(up[node][j-1]!=-1){
      up[node][j] = up[up[node][j-1]][j-1];
    }
    else{
      up[node][j] = -1;
    }
  }
  
  //Traverse children
  for(int child: edges[node]){
    if(child != parent){
      dfs(child, node, d+1);
    }
  }
}

void calculateUpParents(){
  LOG = ceil(log2(n))+1;
  up.assign(n+1, vector<int>(LOG, -1));
  depth.resize(n+1, 0);
  //Initialize DFS from root = 1, root's parent is set as -1
  dfs(1, -1, 0);
}

int getLCA(int u, int v){
  //Ensure u is the deeper node
  if(depth[u] < depth[v]){
    swap(u, v);
  }

  //Lift u to the same depth as v
  int diff = depth[u]-depth[v];
  for(int j=0;j<LOG;++j){
    if((diff>>j)&1){
      u = up[u][j];
    }
  }

  //If u and v meet, then v is an ancestor of u.
  if(u == v)
    return u;

  //Lift both nodes together until they are just below the LCA
  for(int j=LOG-1;j>=0;--j){
    if(up[u][j] != up[v][j]){
      u = up[u][j];
      v = up[v][j];
    }
  }
  
  //LCA is now the immediate parent of both node
  return up[u][0];
}


int main()
{
  int u, v, q;
  cout<<"Enter number of nodes in the tree: ";
  cin>>n;
  edges.assign(n+1, vector<int>(2, 0));
  cout<<"Enter the edges: ";
  for(int i=0;i<n-1;++i){
    cin>>u>>v;
    edges[u].push_back(v);
    edges[v].push_back(u);
  }
  calculateUpParents();
  cout<<"Enter number of queries: ";
  cin>>q;
  while(q--){
    cin>>u>>v;
    cout<<"LCA of ("<<u<<" , "<<v<<") : "<<getLCA(u, v)<<endl;
  }

  return 0;
}

/* Space Complexity: O(n log n) to store the up matrix
   Preprocessing time: O(n log n) because for each n nodes, we iterate upto log n times
   Query time: O(log n) per LCA request
*/




