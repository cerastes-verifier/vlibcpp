# Documentation UI

vlibcpp's documentation looks like cerastes's (https://cerastes.dev/cerastes/doc/) and is served beside it, at
https://cerastes.dev/vlibcpp/doc/. It uses the same Antora default UI, vendored as a zip, with cerastes's
supplemental UI and a few vlibcpp additions.

## Vendored bundle

`antora-ui-default.zip` is a byte-identical copy of cerastes's `doc/ui/antora-ui-default.zip` (cerastes commit
`359c056e77a21d498b8dc175b587903231146675`, the last to change cerastes's `doc/ui/`). Its provenance (antora-ui-default
`master` at `0e38223adfd81eb74d4b1779e158f8ad05ff8923`, downloaded 2026-10-14) is in cerastes's `doc/ui/README.md`.

| | |
|---|---|
| SHA-256 | `e0ac81aad26961a9cd3cf9bce692a598eff4a1bd2822ce73c9cdc13a15a1e70d` |

`doc/build_antora.sh` refuses to build if the zip's SHA-256 differs from its constant `UI_BUNDLE_SHA256`, and passes
the zip to Antora with `--ui-bundle-url`, so a playbook cannot substitute another bundle. When cerastes updates its
bundle, copy the zip and change the constant and this file together.

## Supplemental files (`supplemental/`)

They override the bundle's files of the same path.

| File | What |
|---|---|
| `partials/header-content.hbs` | cerastes's header, for vlibcpp: the lockup with the product name "vlibcpp" as the home link, and a menu with cerastes.dev, the cerastes docs and vlibcpp's repository. |
| `partials/footer-content.hbs` | vlibcpp, its license, its repository and cerastes.dev. |
| `partials/head-title.hbs` | cerastes's, unchanged: the `<title>`, a page's `:page-head-title:` if it sets one, else its title and the playbook's `site.title`. |
| `partials/head-icons.hbs` | cerastes's, unchanged: the brand favicons and `theme-color #161C2E`. |
| `partials/head-styles.hbs` | cerastes's (Archivo from Google Fonts, `site.css`, then `cerastes.css`), with `vlibcpp.css` added last. |
| `partials/head-scripts.hbs` | cerastes's, unchanged: Plausible Analytics, loading `/js/analytics.js` from cerastes.dev's root (the website's repository serves it). |
| `css/cerastes.css` | cerastes's, unchanged: the brand tokens and the overrides (BRAND.md). |
| `css/vlibcpp.css` | vlibcpp's additions: the product name beside the lockup, and the menu links, in Pale on Ink. |

## Copied assets (`supplemental/img/`), byte-identical

Copied from cerastes's `doc/ui/supplemental/img/` (cerastes commit above), where their sources in the brand kit are
recorded.

| File | SHA-256 |
|---|---|
| `cerastes-lockup-on-dark.svg` | `6815f3a0664ef88e5f1fb2d1876bd6ad34fbed861b73a29166519d978e2e7fb1` |
| `favicon.ico` | `3e451ec1b1f033171a94083df2bcdf50d8f8e9b8ad4f72ff3e88ecf959fbf81b` |
| `favicon.svg` | `34cbe30319de898494d43140169b355196ed917e103f7fd5ff239b6468da805e` |
| `apple-touch-icon.png` | `96527ca81684e3ff23bd947b8f24b136e4a0c0632ec5492febb36d22df182233` |

## Licenses

The files copied from cerastes (`partials/head-icons.hbs`, `partials/head-styles.hbs`, `partials/head-scripts.hbs`,
`partials/head-title.hbs`, `css/cerastes.css`, the images, and `partials/header-content.hbs`, which is derived from cerastes's) keep cerastes's
license, Apache-2.0 WITH LLVM-exception, one of vlibcpp's two. The bundle is the Antora default UI, under its own
project's license (https://gitlab.com/antora/antora-ui-default). The files written for vlibcpp carry vlibcpp's SPDX
header.
