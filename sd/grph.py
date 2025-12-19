import numpy as np
import matplotlib.pyplot as plt
from math import isclose

# ---- Parameters ----
b = 0.05
d = 0.02
a0 = 10.0       # IS baseline
a_left = 8.0    # IS left (tariff)
a_right = 12.0  # IS right (FDI)
c0 = 2.0        # LM baseline
c_ease = 0.0    # LM eased (right shift)

def intersection(a, b, c, d):
    denom = b + d
    if isclose(denom, 0):
        return None
    Y = (a - c) / denom
    r = a - b*Y
    return Y, r

Y = np.linspace(0, 220, 500)

# ---- Curves ----
r_IS0 = a0 - b*Y
r_IS_left = a_left - b*Y
r_IS_right = a_right - b*Y
r_LM0 = c0 + d*Y
r_LM_ease = c_ease + d*Y

# ---- Intersections ----
E0 = intersection(a0, b, c0, d)
E_tariff = intersection(a_left, b, c0, d)
E_FDI = intersection(a_right, b, c0, d)
E_lmease_only = intersection(a0, b, c_ease, d)
E_comb_tariff_ease = intersection(a_left, b, c_ease, d)
E_comb_fdi_ease = intersection(a_right, b, c_ease, d)

pts = {
    "E0 (baseline)": E0,
    "E_tariff (IS left, LM₀)": E_tariff,
    "E_FDI (IS right, LM₀)": E_FDI,
    "E_LM_ease_only (IS₀, LM eased)": E_lmease_only,
    "E_tariff + LM eased": E_comb_tariff_ease,
    "E_FDI + LM eased": E_comb_fdi_ease,
}

# ---- Plot Combined Dynamics ----
plt.figure(figsize=(8,5))
plt.plot(Y, r_IS0, label="IS₀ (baseline)")
plt.plot(Y, r_IS_left, label="IS (tariff shock, left)")
plt.plot(Y, r_IS_right, label="IS (FDI, right)")
plt.plot(Y, r_LM0, label="LM₀ (baseline)")
plt.plot(Y, r_LM_ease, label="LM (eased, right shift)")

for name, pt in pts.items():
    if pt:
        plt.scatter(pt[0], pt[1])
        plt.text(pt[0]+2, pt[1]+0.1, f"{name} ({pt[0]:.1f}, {pt[1]:.2f})")

plt.xlabel("Output (Y)")
plt.ylabel("Interest rate (r)")
plt.title("IS–LM Combined Dynamics (all intermediate + initial LM plotted)")
plt.xlim(0, 220)
plt.ylim(0, 12.5)
plt.legend()
plt.grid(True, linestyle="--", linewidth=0.4)
plt.tight_layout()
plt.savefig("combined_full_paths.png")
plt.show()

# ---- Print results ----
print("E0 (baseline):", E0)
print("E_tariff:", E_tariff)
print("E_FDI:", E_FDI)
print("LM easing only:", E_lmease_only)
print("IS left + LM eased:", E_comb_tariff_ease)
print("IS right + LM eased:", E_comb_fdi_ease)
