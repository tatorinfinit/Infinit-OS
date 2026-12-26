/* Infinit OS defaults / presets — session + persistent boot templates.
   Machine = factory knobs. Presets snapshot knobs and optional per-command args.
   once/run applies a preset for one command then restores. */
#ifndef INFINIT_DEFAULTS_H
#define INFINIT_DEFAULTS_H

void defaults_init(void);
/* Shell: defaults|preset …  Returns 0 ok, -1 fail. */
int defaults_cmd(const char *rest);
/* If cmd has stored bare-args, return them; else 0. */
const char *defaults_args_for(const char *cmd);
/* Apply boot preset after disks are up (no-op if none / machine). */
void defaults_boot_load(void);
/* One-line status for settings. */
void defaults_status(void);

#endif
