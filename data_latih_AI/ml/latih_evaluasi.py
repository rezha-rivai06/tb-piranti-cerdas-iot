from pathlib import Path
import pandas as pd
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix, f1_score
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeClassifier

CSV_FILE = Path.home() / "Downloads" / "data" / "dataset_drainase.csv"

df = pd.read_csv(CSV_FILE).dropna().drop_duplicates()
print(f"Total baris bersih: {len(df)}")
print("Distribusi label:\n", df["label"].value_counts().sort_index())

fitur = ["jarak_cm", "debit_lpm", "sampah"]
X = df[fitur]
y = df["label"].astype(int)

def baseline_prediksi(row):
    jarak = row["jarak_cm"]
    debit = row["debit_lpm"]
    sampah = row["sampah"]
    if (0.0 <= jarak <= 15.0) or (debit >= 18.0):
        return 2
    if (0.0 <= jarak <= 40.0) or (debit >= 8.0) or (sampah == 1):
        return 1
    return 0

y_base = df.apply(baseline_prediksi, axis=1).astype(int)
print("\n=== BASELINE (Aturan If-Else / Threshold) ===")
print(f"Accuracy : {accuracy_score(y, y_base):.4f}")
print(f"Macro F1 : {f1_score(y, y_base, average='macro', zero_division=0):.4f}")

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.25, random_state=42, stratify=y
)

model = DecisionTreeClassifier(max_depth=4, random_state=42)
model.fit(X_train, y_train)
y_pred = model.predict(X_test)

print("\n=== MODEL AI (DecisionTreeClassifier - Data Uji) ===")
print(f"Accuracy : {accuracy_score(y_test, y_pred):.4f}")
print(f"Macro F1 : {f1_score(y_test, y_pred, average='macro', zero_division=0):.4f}")
print("Confusion Matrix:\n", confusion_matrix(y_test, y_pred))
print("\nClassification Report:\n", classification_report(y_test, y_pred, zero_division=0))
