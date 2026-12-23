# Crop Recommendation System (MLP & KNN)

A Machine Learning capstone project that recommends the most suitable crop to cultivate based on soil nutrient composition and environmental conditions. It trains, evaluates, and compares a **Multi-Layer Perceptron (MLP)** neural network against a **K-Nearest Neighbors (KNN)** classifier, deployed as an interactive web application.

## Links
* **Live Web App:** [Crop Recommendation System](https://crop-recommendation-mlp-knn.onrender.com/)
* **Colab Notebook:** [Open in Google Colab](./NOTEBOOK.md) (`ML_capstone(MLP,KNN).ipynb`)

## Dataset Overview
* **File:** `Crop_recommendation.csv`
* **Size:** 2,200 samples across 8 columns (0 missing values, 0 duplicate records)
* **Target Classes:** 22 balanced crops (`apple`, `banana`, `blackgram`, `chickpea`, `coconut`, `coffee`, `cotton`, `grapes`, `jute`, `kidneybeans`, `lentil`, `maize`, `mango`, `mothbeans`, `mungbean`, `muskmelon`, `orange`, `papaya`, `pigeonpeas`, `pomegranate`, `rice`, `watermelon`)
* **Input Features (7):**
  * **N** — Nitrogen content in soil (0 – 140)
  * **P** — Phosphorus content in soil (5 – 145)
  * **K** — Potassium content in soil (5 – 205)
  * **temperature** — Ambient temperature in °C (8.83 – 43.68)
  * **humidity** — Relative humidity in % (14.26 – 99.98)
  * **ph** — Soil pH value (3.50 – 9.94)
  * **rainfall** — Rainfall in mm (20.21 – 298.56)

## Methodology & Pipelines
1. **Preprocessing:** Numerical coercion, mean imputation fallback, and `LabelEncoder` for the 22 crop classes.
2. **Data Split:** 80/20 stratified train–test split (`random_state=42`) — **1,760 training samples**, **440 testing samples** (20 per crop).
3. **Feature Scaling:** `StandardScaler` wrapped inside a `scikit-learn` `Pipeline` for both models to prevent data leakage.
4. **Model Configurations:**
   * **MLP Classifier:** `hidden_layer_sizes=(64, 32)`, `activation='relu'`, `solver='adam'`, `max_iter=500`, `random_state=42`
   * **KNN Classifier:** `n_neighbors=5`, `metric='euclidean'`, `weights='uniform'`

## Model Performance Comparison

| Metric | MLP Classifier | KNN Classifier |
| :--- | :---: | :---: |
| **Accuracy** | **0.9909 (99.09%)** | 0.9795 (97.95%) |
| **Precision (Weighted)** | **0.9915** | 0.9804 |
| **Recall (Weighted)** | **0.9909** | 0.9795 |
| **F1 Score (Weighted)** | **0.9909** | 0.9793 |

**Best Performing Model:** **MLP** outperformed KNN across every evaluation metric on the 440-sample test set.

## Key Visualizations & Features in the Notebook
* Class distribution bar plot, feature histograms, and correlation heatmap
* Full `classification_report` and confusion matrices for both MLP and KNN
* Side-by-side metric comparison bar chart
* Interactive `ipywidgets` prediction interface for testing custom soil and weather inputs

## Tech Stack
`Python` · `Pandas` · `NumPy` · `Scikit-learn` · `Matplotlib` · `Seaborn` · `ipywidgets` · `Google Colab` · `Render`
