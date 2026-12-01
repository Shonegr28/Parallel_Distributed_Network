import matplotlib.pyplot as plt

sizes = [1e3, 1e4, 1e5, 1e6, 1e7]

same = [0.000425, 0.008124, 0.000632, 0.006743, 0.068456]
diff = [0.009378, 0.008908, 0.006465, 0.012850, 0.098989]

plt.plot(sizes, same, marker='o', label='Same Node')
plt.plot(sizes, diff, marker='o', label='Different Node')

plt.xscale('log')
plt.xlabel('Message Size')
plt.ylabel('Time (seconds)')
plt.title('MPI Ping-Pong Performance')
plt.legend()
plt.grid()

plt.show()