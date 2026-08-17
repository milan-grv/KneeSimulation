import numpy as np
import pandas as pd
import matplotlib
import pyvista as pv

def main():
    print("   KneeSimulation Python Environment    ")
    print(f"[NumPy] Version: {np.__version__}")
    print(f"[Pandas] Version: {pd.__version__}")
    print(f"[Matplotlib] Version: {matplotlib.__version__}")
    print(f"[PyVista] Version: {pv.__version__}")
    print("\n-> Python Environment is fully operational!")

if __name__ == "__main__":
    main()