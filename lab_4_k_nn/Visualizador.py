import pandas as pd
from sklearn.metrics import silhouette_score
import matplotlib.pyplot as plt

def compute_silhouette(filename, label="Método"):
    df = pd.read_csv(filename)
    X = df[['x', 'y']].values
    labels = df['cluster'].values

    # Filtrar puntos de ruido (DBSCAN usa -1 para ruido)
    mask = labels != -1
    if len(set(labels[mask])) < 2:
        print(f"{label}: No hay suficientes clusters válidos para calcular silueta.")
        return

    score = silhouette_score(X[mask], labels[mask])
    print(f"{label}: Coeficiente de silueta = {score:.4f}")

compute_silhouette("points_with_clusters_BF.csv", "DBSCAN Fuerza Bruta")
compute_silhouette("points_with_clusters_KD.csv", "DBSCAN KD-Tree")

def plot_clusters(filename, title):
    df = pd.read_csv(filename)
    plt.figure(figsize=(6, 6))
    scatter = plt.scatter(df['x'], df['y'], c=df['cluster'], cmap='tab10', s=10)
    plt.title(title)
    plt.xlabel("x")
    plt.ylabel("y")
    plt.grid(True)
    plt.colorbar(scatter, label="Cluster ID")
    plt.tight_layout()
    plt.show()

# Visualizar clusters de fuerza bruta
plot_clusters("points_with_clusters_BF.csv", "DBSCAN - Fuerza Bruta")

# Visualizar clusters con KD-Tree
plot_clusters("points_with_clusters_KD.csv", "DBSCAN - KD-Tree")
