import Mathlib.Algebra.Order.BigOperators.Ring.Finset
import Mathlib.Data.Int.Basic
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Ring
import Mathlib.Data.Fintype.Card

/-! Soundness of the deficit bound for simultaneous CHSH search.
All counts are integers. The search program uses the unscaled target. -/
namespace Chsh
open Finset

/-- Any column with t further hits and deficit d can improve its peak
by at most t * max(0,r-d) / r. -/
theorem column (r t d : ℤ) (ht : 0 ≤ t) (hr : t ≤ r) (hd : 0 ≤ d) :
    r*(t-d) ≤ t*max 0 (r-d) := by
  have hm := mul_le_mul_of_nonneg_left (le_max_right 0 (r-d)) ht
  linarith [mul_le_mul_of_nonneg_right hr hd]

variable {X Y : Type} [Fintype X] [Fintype Y]

/-- Row-by-row certificates can be summed even though the players must use
one common set of column answers. 'hits' is the completed 0/1 incidence
matrix on previously unassigned rows, and 'prior' counts assigned hits. -/
theorem prune (r D : ℤ) (hr : 0 ≤ r) (prior peak : Y → ℤ)
    (hits cap : X → Y → ℤ) (best : X → ℤ)
    (hp : ∀ y, prior y ≤ peak y)
    (hh : ∀ x y, 0 ≤ hits x y)
    (ht : ∀ y, (∑ x, hits x y) ≤ r)
    (hc : ∀ y, prior y + ∑ x, hits x y ≤ D)
    (hcap : ∀ x y, 0 ≤ cap x y)
    (hpay : ∀ x y, peak y < D →
      hits x y * max 0 (r - (peak y - prior y)) ≤ cap x y)
    (hbest : ∀ x, (∑ y, cap x y) ≤ best x) :
    r*((∑ y, (prior y + ∑ x, hits x y)) - ∑ y, peak y) ≤ ∑ x, best x := by
  have per (y : Y) : r*(prior y + (∑ x, hits x y) - peak y) ≤ ∑ x, cap x y := by
    by_cases he : peak y < D
    · have h := column r (∑ x, hits x y) (peak y-prior y)
          (sum_nonneg (fun x _ => hh x y)) (ht y) (sub_nonneg.mpr (hp y))
      rw [sum_mul] at h
      have h' := h.trans (sum_le_sum (fun x _ => hpay x y he))
      linarith
    · have hi : prior y + (∑ x, hits x y) - peak y ≤ 0 := by linarith [hc y]
      exact (mul_nonpos_of_nonneg_of_nonpos hr hi).trans (sum_nonneg (fun x _ => hcap x y))
  rw [← sum_sub_distrib, mul_sum]
  refine (sum_le_sum (fun y _ => per y)).trans ?_
  rw [sum_comm]
  exact sum_le_sum (fun x _ => hbest x)

/-- The row cap follows from the maximum degree of any completed row. -/
theorem clip (r D : ℤ) (hr : 0 ≤ r) (h c : Y → ℤ) (g : ℤ)
    (hh : ∑ y, h y ≤ D) (hc : ∀ y, c y ≤ r*h y)
    (hg : ∑ y, c y ≤ g) : ∑ y, c y ≤ min g (r*D) := by
  refine le_min hg ?_
  have he := sum_le_sum (s := univ) (fun y _ => hc y)
  rw [← mul_sum] at he
  exact he.trans (mul_le_mul_of_nonneg_left hh hr)

def witness : Nat :=
  ((List.range 16).map fun x =>
    ((List.range 16).filter fun y =>
      ((x &&& (x >>> 1) &&& 5) ^^^ (y &&& (y <<< 1) &&& 10)) == (x &&& y)).length).sum

theorem hundred : witness = 100 := by decide

#print axioms column
#print axioms prune
#print axioms clip
#print axioms hundred
end Chsh
