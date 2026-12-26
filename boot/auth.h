/* Infinit OS multi-user auth, capabilities, and smart democracy. */
#ifndef INFINIT_AUTH_H
#define INFINIT_AUTH_H

typedef unsigned int u32;
typedef unsigned char u8;

/* Called from kernel after IFS is up. */
void auth_init(void);

/* Password: stores H:<hex> hash; accepts legacy plaintext and upgrades.
 * Root pass is cosmic-locked: never writable without auth_root_pass_allow_once()
 * after proving the current root password. Democracy cannot touch it. */
int auth_pass_ok(const char *user, const char *plain);
int auth_pass_set(const char *user, const char *plain);
int auth_pass_strong(const char *plain); /* length >= 4 */
void auth_root_pass_allow_once(void); /* after successful root old-pass check only */

/* Roles */
int auth_is_root(const char *user);
int auth_is_admin(const char *user); /* root, admin marker, or admin cap */

/*
 * Capability check. Root always wins.
 * Admin with inherit_root (granted by root) may use root-tier actions.
 * Otherwise only explicit caps in users/<you>/caps.
 */
int auth_may(const char *user, const char *action);

/*
 * Path visibility. Root sees all. Admin with inherit sees all.
 * Everyone may see their own /users/<name> tree.
 * Extra paths only when a higher-up granted: permit grant USER see PATH|*.
 */
int auth_may_see(const char *user, const char *path);

/* Downward grant/revoke. Upward only via democracy strict majority. */
int auth_grant(const char *actor, const char *target, const char *action, const char *param);
int auth_revoke(const char *actor, const char *target, const char *action);
int auth_inherit_set(const char *actor, const char *target, int on);
void auth_caps_list(const char *user);

/* Democracy: root enables; root picks voters; strict majority > 50%.
 * Self-running: votes auto-tally when decided (no babysitter).
 * Anti-fraud: one ballot per voter; no duplicate open elections.
 * Optional delithium: PQ-oriented ballot seals.
 * Toggle audit: /users/root/auth/toggle.log append-only via auth; shell rewrite
 * blocked for everyone below root. No top-level /gov folder — account state
 * lives under root's user tree. Off → public restore challenge (separate from root). */
int auth_gov_enabled(void);
int auth_gov_set(const char *actor, int on);
int auth_gov_voter(const char *actor, const char *user, int add);
void auth_gov_voters_list(void);
void auth_gov_log_show(void); /* print who turned democracy on/off */
int auth_gov_challenge_open(const char *actor, const char *note); /* public restore */
int auth_gov_propose(const char *actor, const char *action, const char *target, const char *note);
int auth_gov_vote(const char *actor, int id, int yes);
int auth_gov_tally(const char *actor, int id); /* apply if passed; actor "auto" for system */
void auth_gov_status(int id); /* id<0 → list open */
int auth_gov_delithium(void);
int auth_gov_delithium_set(const char *actor, int on);
void auth_gov_poll(void); /* idle: auto-tally decided open votes */
/* Shell put/del/ren: 1 = path is gov audit/challenge — lower-than-root blocked.
 * toggle.log: non-root blocked. challenge votes: nobody via shell (auth only). */
int auth_gov_shell_locked(const char *path);

/* Shell entry points */
void cmd_permit(const char *rest);
void cmd_gov(const char *rest);

/* True if democracy currently blocks root from revoking target/action. */
int auth_revoke_blocked(const char *target, const char *action);

#endif
