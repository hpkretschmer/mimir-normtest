#include <sstream>

#include <doctest/doctest.h>

#include <mim/driver.h>

#include <mim/ast/parser.h>

#include <mim/plug/normtest/autogen_norm.h>

using namespace mim;

TEST_CASE("normtest: the structural matcher falls back to Check") {
    Driver driver;
    auto& w     = driver.world();
    auto ast    = ast::AST(w);
    auto parser = ast::Parser(ast);
    // Without its library, the plugin does not normalize the terms on construction.
    auto source = std::istringstream(R"(
        import normtest;
        extern lam yes_fallback (a: normtest.Box 2, b: «2; normtest.Box 1»): Nat = normtest.pair (a, b);
        extern lam yes_plain (a b: «2; normtest.Box 2»): Nat = normtest.pair (a, b);
        extern lam no_mismatch (a: normtest.Box 2, b: «2; normtest.Box 2»): Nat = normtest.pair (a, b);
    )");
    auto file   = parser.import(source, "fallback.mim");
    REQUIRE(file);
    file->bind(ast);
    ast.error().ack();
    file->compile(ast);

    driver.load("normtest");
    for (auto [flags, entry] : ast.flags2annex())
        if (!fe::lookup(w.annexes().flags2entry(), flags)) w.annexes().attach(flags, entry.sym, entry.def);

    size_t num_terms = 0;
    for (auto mut : w.externals().muts()) {
        auto lam = mut->as<Lam>();
        INFO("term `", lam->sym(), "`");
        auto app  = lam->body()->as<App>();
        auto sym  = lam->sym().view();
        auto zero = sym.starts_with("yes_") ? w.lit_nat_0() : nullptr;

        CHECK(plug::normtest::normalize_pair(app->type(), app->callee(), app->arg()) == zero);
        CHECK(plug::normtest::normalize_pair_check(app->type(), app->callee(), app->arg()) == zero);
        CHECK(plug::normtest::normalize_pair_match(app->type(), app->callee(), app->arg())
              == (sym == "yes_fallback" ? nullptr : zero));
        ++num_terms;
    }
    CHECK(num_terms == 3);
}
