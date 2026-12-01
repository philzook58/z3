/*++
Copyright (c) 2026 Microsoft Corporation

Module Name:

    alpha_canon_simplifier.h

Abstract:

    Rename every bound variable to one symbol.

    Quantifier bodies use de Bruijn indices, so the result is alpha-equivalent
    to the input. Hash consing compares binder names, so alpha-equivalent
    quantifiers with different names are distinct terms. After renaming they
    are the same term, and the solver no longer has to search to identify them.

--*/
#pragma once

#include "ast/simplifiers/dependent_expr_state.h"
#include "ast/rewriter/rewriter_def.h"

class alpha_canon_simplifier : public dependent_expr_simplifier {

    struct rw_cfg : public default_rewriter_cfg {
        ast_manager& m;
        symbol       m_name;
        rw_cfg(ast_manager& m) : m(m), m_name("x") {}

        bool reduce_quantifier(quantifier* q, expr* new_body, expr* const* new_patterns,
                               expr* const* new_no_patterns, expr_ref& result, proof_ref& result_pr) {
            unsigned n = q->get_num_decls();
            buffer<symbol> names;
            for (unsigned i = 0; i < n; ++i)
                names.push_back(m_name);
            if (is_lambda(q))
                result = m.mk_lambda(n, q->get_decl_sorts(), names.data(), new_body);
            else
                result = m.mk_quantifier(q->get_kind(), n, q->get_decl_sorts(), names.data(), new_body,
                                         q->get_weight(), q->get_qid(), q->get_skid(),
                                         q->get_num_patterns(), new_patterns,
                                         q->get_num_no_patterns(), new_no_patterns);
            result_pr = nullptr;
            return true;
        }
    };

    rw_cfg                m_cfg;
    rewriter_tpl<rw_cfg>  m_rw;

public:
    alpha_canon_simplifier(ast_manager& m, params_ref const& p, dependent_expr_state& fmls)
        : dependent_expr_simplifier(m, fmls), m_cfg(m), m_rw(m, false, m_cfg) {}

    char const* name() const override { return "alpha-canon"; }

    void reduce() override {
        expr_ref new_curr(m);
        for (unsigned idx : indices()) {
            auto d = m_fmls[idx];
            if (!has_quantifiers(d.fml()))
                continue;
            m_rw(d.fml(), new_curr);
            if (new_curr != d.fml())
                m_fmls.update(idx, dependent_expr(m, new_curr, nullptr, d.dep()));
        }
        m_rw.reset();
    }
};
