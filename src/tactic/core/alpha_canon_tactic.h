/*++
Copyright (c) 2026 Microsoft Corporation

Module Name:

    alpha_canon_tactic.h

Tactic Documentation:

## Tactic alpha-canon

### Short Description

Rename all bound variables to one name, so that alpha-equivalent quantifiers
and lambdas become the same term.

### Long Description

Binder names do not affect meaning, since bodies use de Bruijn indices, but
hash consing compares them. Formulas that differ only in binder names are
therefore distinct terms, and the solver has to search to identify them.
This can turn queries that are unsat by propositional reasoning into
timeouts. The tactic rebuilds every quantifier with a single binder name.

It can also be added to a solver as a simplifier, which leaves the caller's
terms and binder names unchanged.

### Example

```z3
(declare-fun P (Int) Bool)
(assert (forall ((a Int)) (P a)))
(assert (not (forall ((b Int)) (P b))))
(apply alpha-canon)
```

### Notes

* does not support proofs

--*/
#pragma once

#include "tactic/dependent_expr_state_tactic.h"
#include "ast/simplifiers/alpha_canon_simplifier.h"
#include "ast/simplifiers/dependent_expr_state.h"
#include "tactic/tactic.h"

inline tactic * mk_alpha_canon_tactic(ast_manager & m, params_ref const & p = params_ref()) {
    return alloc(dependent_expr_state_tactic, m, p,
        [](auto& m, auto& p, auto& s) -> dependent_expr_simplifier* {
            return alloc(alpha_canon_simplifier, m, p, s);
        });
}

Z3_ADD_TACTIC(alpha_canon, "alpha-canon", "rename bound variables so alpha-equivalent quantifiers become the same term.", mk_alpha_canon_tactic(m, p));
Z3_ADD_SIMPLIFIER(alpha_canon, "alpha-canon", "rename bound variables so alpha-equivalent quantifiers become the same term.", alloc(alpha_canon_simplifier, m, p, s));
