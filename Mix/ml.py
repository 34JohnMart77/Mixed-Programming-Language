"""A small, runnable machine-learning classification example.

Install the dependency with: python -m pip install scikit-learn
Then run: python machine_learning_example.py
"""

from sklearn.datasets import load_iris
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score, classification_report
from sklearn.model_selection import train_test_split
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler


def main() -> None:
    # Iris is a built-in sample dataset: each row contains four flower
    # measurements, and the label is one of three iris species.
    iris = load_iris()
    features = iris.data
    labels = iris.target

    x_train, x_test, y_train, y_test = train_test_split(
        features,
        labels,
        test_size=0.2,
        random_state=42,
        stratify=labels,
    )

    # A pipeline applies scaling consistently during training and prediction.
    model = make_pipeline(
        StandardScaler(),
        LogisticRegression(max_iter=1_000, random_state=42),
    )
    model.fit(x_train, y_train)

    predictions = model.predict(x_test)
    print(f"Test accuracy: {accuracy_score(y_test, predictions):.2%}")
    print("\nPer-species results:")
    print(
        classification_report(
            y_test,
            predictions,
            target_names=iris.target_names,
            zero_division=0,
        )
    )

    # Predict the species for one new flower measurement.
    sample = [[5.1, 3.5, 1.4, 0.2]]
    predicted_class = model.predict(sample)[0]
    print(f"Sample prediction: {iris.target_names[predicted_class]}")


if __name__ == "__main__":
    main()
