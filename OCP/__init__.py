"""Expose the locally built OCCT wing operations under the agent's import paths."""
import sys
from . import _native

for name in dir(_native):
    if not name.startswith("_"):
        sys.modules[f"{__name__}.{name}"] = getattr(_native, name)
