import networkx as nx
import metis

if __name__ == "__main__":
    e = nx.Graph()
    with open("./Data/Tree.txt", "r") as file:
        nodes, workers = tuple(file.readline().split())
        nodes, workers = int(nodes), int(workers)
        time = file.readline().split()
        for i in range(nodes):
            e.add_node(i + 1, load=float(time[i]))
        for i in range(nodes - 1):
            u, v, w = tuple(file.readline().split())
            u, v, w = int(u), int(v), float(w)
            e.add_edge(u, v, weight=w)
    edgecuts, parts = metis.part_graph(e, workers)
    with open("./Data/Parts.txt", "w") as file:
        file.write(str(workers) + '\n')
        for part in parts:
            file.write(str(part) + " ")