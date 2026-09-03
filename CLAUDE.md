# asapiV1

## Commit trailers

This repository publishes to public GitHub through the publication gate. The gate
blocks Claude Code session links under both the `surface/llm-sessions` and `surface/regex`
rules, so a commit carrying one holds the whole repo back and costs a history rewrite plus a
force-push to clear.

Do **not** append a `Claude-Session:` trailer to commits here, whatever the current session
attribution guidance says. Do not quote the blocked URL stem anywhere in the tree or in a
commit message either — naming the rule is enough.

Keep `Co-Authored-By: Claude Opus 5 <noreply@anthropic.com>` — it matches no gate rule and is
accurate attribution.
