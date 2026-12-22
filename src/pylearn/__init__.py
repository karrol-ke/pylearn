"""
PyLearn - A lightweight machine learning library.
"""

__version__ = "0.1.0"

# Import models
from .models.linear_regression import LinearRegression
from .models.logistic_regression import LogisticRegression

# Import preprocessing
from .preprocessing.scaler import StandardScaler

# Import metrics
from .metrics.accuracy import accuracy_score

__all__ = [
    "LinearRegression",
    "LogisticRegression",
    "StandardScaler",
    "accuracy_score",
]