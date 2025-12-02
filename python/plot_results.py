import csv
import sys
import matplotlib.pyplot as plt

def plot_nodes(csvpath):
    xs=[]; ys=[]; rs=[]
    with open(csvpath,'r') as f:
        r = csv.DictReader(f)
        for row in r:
            xs.append(float(row['x']))
            ys.append(float(row['y']))
            rs.append(float(row['radius']))
    plt.figure(figsize=(6,6))
    plt.scatter(xs,ys,s=[(r*1000)**2 for r in rs], c=rs, cmap='viridis')
    plt.colorbar(label='radius (m)')
    plt.xlabel('x (m)')
    plt.ylabel('y (m)')
    plt.title('Arterial tree nodes')
    plt.axis('equal')
    plt.show()

if __name__=='__main__':
    if len(sys.argv)<2:
        print('Usage: python plot_results.py data/tree_nodes.csv')
    else:
        plot_nodes(sys.argv[1])
