import matplotlib.pyplot as plt

# Results from tst.cpp
INSERTION_TIMES = [361, 363, 112]
SEARCH_TIMES = [212, 79, 12]
LABELS = ['Compressed\nBurst Trie', 'std::set', 'std::unordered\n_set']

def plot_insertion():
    plt.figure(figsize=(8, 6))
    bars = plt.bar(LABELS, INSERTION_TIMES, color=['green', 'orange', 'red'], width=0.5)
    
    for bar in bars:
        height = bar.get_height()
        plt.text(bar.get_x() + bar.get_width()/2., height + 10,
                f'{int(height)} ms', ha='center', va='bottom', fontsize=11)
    
    plt.ylabel('Time (milliseconds)')
    plt.title('Insertion Time - 370,000 Words')
    plt.ylim(0, max(INSERTION_TIMES) * 1.2)
    plt.grid(axis='y', alpha=0.3)
    plt.tight_layout()
    plt.show()

def plot_search():
    plt.figure(figsize=(8, 6))
    bars = plt.bar(LABELS, SEARCH_TIMES, color=['green', 'orange', 'red'], width=0.5)
    
    for bar in bars:
        height = bar.get_height()
        plt.text(bar.get_x() + bar.get_width()/2., height + 5,
                f'{int(height)} ms', ha='center', va='bottom', fontsize=11)
    
    plt.ylabel('Time (milliseconds)')
    plt.title('Search Time - 100,000 Queries')
    plt.ylim(0, max(SEARCH_TIMES) * 1.2)
    plt.grid(axis='y', alpha=0.3)
    plt.tight_layout()
    plt.show()

if __name__ == '__main__':
    print("Graph 1: Insertion Time")
    plot_insertion()
    
    print("\nGraph 2: Search Time")
    plot_search()
    
    print("\nDone!")
