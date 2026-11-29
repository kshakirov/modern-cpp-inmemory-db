# Wiki Maintenance

## Sources and publication

The repository and GitHub Wiki are separate Git repositories.

- Reviewed project HEAD: 0db4d19b8ba409657a83f7acd1060a0b979780eb, branch dev.
- Reviewed live Wiki HEAD: 2ddd64102e780aa60cf9823e3c52b2aa15a0746d.
- The live Wiki is the currently published site, not an automatic rendering of context/wiki.
- Going forward, tracked context/wiki/*.md pages are the editable source for this reorganization; [Current Status](Current-Status) is the single authoritative implementation snapshot within them.
- WIKI_REORGANIZATION_TASK.md is an input task, not a page to publish. Editor backups ending in ~ must never be published.
- Existing externally published research pages are imported and preserved locally.

Use flat hyphenated filenames and relative links without .md. GitHub Wiki supplies page routing; directories are not needed to express navigation.

## Preliminary inventory and mapping

| Existing page/source | Finding | Destination/action |
| --- | --- | --- |
| Home | Minimal introduction; first-approach link target contains a space and differs from filename | Replace with navigational Home; retain research separately |
| first-approach | Philosophy; unfinished code fence | Preserve unchanged, link from Historical Documents |
| what_are_we_building | Useful vision; outdated “next problem” | Preserve; current explanation in Architecture |
| Relational Stand strategy | Outdated status; local/live filenames differ | Keep local original; publish preserved copy under existing live slug |
| Value Semantics note | Published only in Wiki clone | Import verbatim; historical/supplementary link |
| Logical Operations summary | Published only in Wiki clone | Import verbatim; link ADR 0004 |
| 2026-10-11 inventory | Outdated operator states | Preserve in doc; Current Status replaces it as live summary |
| README | GCC 15, lazy execution and schema-safety claims exceed checked code | Do not rewrite in this task; link current Wiki; list README update as release debt |
| ADR 0001–0004 | Historical decisions/older implementation names | Preserve paths and chronology |
| Navigation/status/operator pages | Missing or scattered | New Home, Sidebar and architecture/operator pages |

Architecture-first inspiration: [Sclerotix kernel page](https://github.com/kshakirov/Sclerotix/wiki/kernel), inspected during this task. Borrow component responsibilities and boundaries, not its HTTP pipeline, implementation claims or guarantees.

## Publication procedure

1. Review the documentation changes and the old-to-new mapping above.
2. Confirm source revision still matches the intended release snapshot; update statuses after code packaging is verified.
3. Clone https://github.com/kshakirov/modern-cpp-inmemory-db.wiki.git.
4. Copy only the reviewed page manifest from context/wiki. Preserve other existing Wiki pages; do not mirror-delete the Wiki repository.
5. Check relative page targets, source paths and the staged diff. Commit a Wiki change separately.
6. Obtain owner approval before pushing to the external Wiki; do not infer approval from local file edits.
7. Push the reviewed Wiki commit, then check Home, Sidebar and representative operator links on the published site.

At draft time publication has not occurred. Repository documentation commits and Wiki commits must be reported separately. [Tests and Verification](Tests-and-Verification) records code evidence; Wiki formatting has no bearing on test results.
