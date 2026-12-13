# AUTH_PASSWORD Investigation Report

**Date/time:** 2026-12-13T13:08:05.200+01:00  
**Project:** Aim Trainer  
**Investigation mode:** Read-only except for creating this report  
**Credential values:** Intentionally omitted in full and in recoverable form

## 1. Executive Summary

The investigated `AUTH_PASSWORD` values are **Epic Games Launcher exchange codes**, not an Aim Trainer password, MCP key, OpenCode credential, or test fixture.

**Classification:** **3 — Generated temporary credential.**  
**Confidence in classification:** **Very high (approximately 99%).**

The classification is supported by all of the following independent evidence:

- the accompanying parameter is `AUTH_TYPE=exchangecode`;
- the launch parameters also identify Epic's production launcher environment;
- Epic's official documentation defines this exact `AUTH_PASSWORD` field as the launcher-provided exchange code;
- the installed EOS SDK describes exchange codes as **short-lived and one-time use**;
- Epic's current support documentation states that online-mode launcher exchange codes are valid for **5 minutes**;
- `FabAuthentication.cpp` in the installed UE 5.9 source reads this exact field and passes it to `EOS_Auth_Login` as `EOS_LCT_ExchangeCode`.

Two distinct 32-character values were generated during different Unreal Editor launches on 2026-12-12. They were real temporary credentials at generation time, but their documented five-minute lifetime means they should now be expired. No credential validation or external authorization request was performed.

The immediate credential-reuse risk is therefore assessed as **very low**. The historical logs still must not be published, and any separately derived account sessions cannot be evaluated from these log entries.

## 2. Discovery Context

The earlier security audit identified `AUTH_PASSWORD` in:

```text
Saved/Logs/AimTrainer.log
Saved/Logs/AimTrainer-backup-2026.12.12-14.58.52.log
```

Investigation of the versions stored in Git history established:

| Evidence | Result |
|---|---|
| Occurrences in each historical file | 2 |
| Value length | 32 characters |
| Placeholder `unused` | Not used for `AUTH_PASSWORD` |
| `AUTH_TYPE` | `exchangecode` |
| `AUTH_LOGIN` | `unused` |
| Distinct values across the two files | 2 |
| Repeated value within each file | Same value repeated by startup metadata and command-line logging |

The duplicate line within a file is normal for startup logging: Unreal records launch metadata in more than one startup message. It does not imply two independent credentials in that file.

The historical `AimTrainer.log` begins with a timestamp around `15.00.05` on 2026-12-12. The older backup log begins around `14.44.56`. Their values are different, consistent with codes generated for separate editor launches.

No complete credential-bearing log line is reproduced in this report.

## 3. Origin Investigation

### 3.1 Component that created the log entries

The entries were written by **Unreal Engine's startup logging** while launching `UnrealEditor.exe` with `AimTrainer.uproject`.

Relevant startup fields include Epic-specific launch parameters such as:

- `AUTH_TYPE=exchangecode`;
- `AUTH_LOGIN=unused`;
- `epicapp=UE_5.9`;
- `epicenv=Prod`;
- `EpicPortal`.

This is the documented launch shape used by Epic Games Launcher, not the shape of an OpenCode or Aim Trainer configuration option.

### 3.2 Component that generated the values

The supported origin is **Epic Games Launcher**.

Epic's Auth Interface documentation states that the Launcher supplies an exchange code to an application in its command line. The `AUTH_PASSWORD` field contains that exchange code, while `AUTH_TYPE=exchangecode` selects `EOS_LCT_ExchangeCode` during login.

The installed EOS SDK header, `eos_auth_types.h`, independently states that this credential type is:

- a **short-lived one-time use exchange code**;
- normally supplied through command-line parameters from the launcher that generated it;
- intended to be consumed through `EOS_Auth_Login` as soon as possible.

### 3.3 Component that consumes the value

The installed **Fab plugin** contains a direct consumer of this exact launch convention:

- `FabAuthentication.cpp`, lines 504–511, checks `AUTH_TYPE` for `exchangecode` and reads `AUTH_PASSWORD`;
- lines 517–527 assign `EOS_LCT_ExchangeCode` and pass the value to `EOS_Auth_Login`.

The relevant historical logs also contain `LogFab: Plugin initialized` during those editor sessions.

Other EOS/Online Subsystem components can consume the same launch parameters. The inspected logs did not provide a definitive exchange-code success/failure record proving which component actually consumed each code. Therefore:

- **Fab is a confirmed compatible consumer, not a proven exclusive consumer.**
- The actual component that completed each login, if any, remains undetermined.

### 3.4 Documented lifetime

Epic's official support article `Why am I getting an EOS_Auth_ExchangeCodeNotFound error during EOS_Auth_Login?` states that, in online mode, launcher exchange codes are valid for **5 minutes after generation**.

Epic's enum documentation independently describes exchange codes as **short-lived** and **one time use**.

Sources:

- `https://dev.epicgames.com/community/learning/knowledge-base/LeG69/epic-online-services-why-am-i-getting-an-eos_auth_exchangecodenotfound-error-during-eos_auth_login`
- `https://dev.epicgames.com/docs/api-ref/enums/eos-e-login-credential-type`
- `https://dev.epicgames.com/documentation/unreal-engine/online-subsystem-eos-plugin-in-unreal-engine`

## 4. Related Component Identification

| Candidate component | Assessment | Evidence |
|---|---|---|
| Epic Games Launcher | **Credential generator** | Exact documented launcher argument structure and exchange-code type. |
| Unreal Editor startup/logging | **Log-entry origin and credential recipient** | Project launch command is recorded in Unreal's own startup log. |
| Fab / EOS authentication | **Confirmed compatible consumer** | Installed Fab source reads this exact field and calls `EOS_Auth_Login`. |
| Other Unreal EOS/Online services | Possible consumers | Installed engine contains other supported consumers of the same arguments. |
| MCP integration | **Not indicated** | No MCP-specific `AUTH_PASSWORD` configuration was found; historical MCP credential fields reviewed earlier were empty. |
| OpenCode | **Not indicated** | `opencode.json` contains no `AUTH_PASSWORD`, `AUTH_TYPE`, or exchange-code setting. |
| Aim Trainer application code | **Not indicated** | No corresponding setting or credential generator exists in Source/Config. |
| Test infrastructure | **Not indicated** | Values occur in launcher startup logs, not an automation fixture or test assignment. |

The credential was not created by the M1 implementation. Its presence predates the M1 work and is associated with the way Unreal Editor was launched.

## 5. Git History Findings

### Commit scope

All Git history available through `--all` contains one commit:

```text
a3cd241f58a25367c2b6e5438b23c696787afcf9
Timestamp: 2026-12-12T16:07:07+01:00
Subject: first commit
```

Both credential-bearing log files are present in that initial commit. No earlier local commit exists through which to trace a longer introduction history.

### Values across history

- `Saved/Logs/AimTrainer.log` and `Saved/Logs/AimTrainer-backup-2026.12.12-14.58.52.log` contain **different** exchange codes.
- Each file repeats its own code twice through startup metadata and command-line logging.
- There are therefore **two unique 32-character values across four occurrences**, not four independent secrets.
- `Saved/Logs/AimTrainer-backup-2026.12.12-17.43.47.log` in the current working tree matches the value in the historical main log, corroborating the launch/log-rotation relationship.

No additional historical file containing `AUTH_PASSWORD` was identified by the Git-history keyword scan. No commit-to-commit value change can be assessed because only one commit exists.

## 6. Current Project Findings

### Current logs

- Current backup logs contain the same two historical values; **no new unique exchange-code value was found** during this investigation.
- The current `Saved/Logs/AimTrainer.log` does not contain `AUTH_PASSWORD`.
- `AUTH_TYPE=exchangecode` accompanies the older backup-log values.
- Current files remain under the ignored `Saved/` directory.

### Configuration and environment

No `AUTH_PASSWORD` or corresponding exchange-code configuration was found in:

```text
opencode.json
AimTrainer.uproject
Config/DefaultEngine.ini
Config/DefaultGame.ini
Config/DefaultInput.ini
Config/DefaultEditor.ini
Source/
Content/
Saved/Config/
```

No environment variable matching `AUTH_PASSWORD`, `AUTH_TYPE`, `AUTH_LOGIN`, or the reviewed Epic-related names was found.

`Docs/GITHUB_PUBLICATION_PREFLIGHT_REPORT.md` mentions the variable name for security reporting but contains no credential assignment or recoverable value.

### Running components

- An `UnrealEditor` process is running, and current logs show that Fab initializes successfully.
- No `EpicGamesLauncher` process was detected during the process check.
- The current editor process command line could not be read because of process access restrictions. Therefore its launch arguments were not independently inspected.
- Absence of a new exchange-code entry in the current main log is consistent with a direct editor launch without a newly supplied Launcher code, but that launch method is not asserted as proven.

## 7. Credential Classification

### Selected category: Generated temporary credential

**Confidence: Very high (approximately 99%).**

The value is not classified as:

- a long-lived account password;
- a placeholder;
- a test credential;
- an MCP API key;
- an Aim Trainer application secret;
- an unknown random string.

It is classified as a real-at-generation **Epic Launcher exchange code** because the argument type, launcher metadata, Epic documentation, EOS SDK definition, and Fab consumer all agree.

### Validity classification

**The two historical codes are assessed as expired with high confidence.**

Reasoning:

1. Their launcher startup timestamps are on 2026-12-12.
2. Epic documents a five-minute validity period for Launcher exchange codes.
3. This investigation occurs on 2026-12-13, far beyond that period.
4. Exchange codes are also single-use, so successful prior consumption would independently prevent replay.

No external validation was used, so this is a documentation- and time-based assessment rather than a server-confirmed revocation status.

## 8. Security Risk Assessment

### Potential access at generation time

While valid, an exchange code could be submitted to Epic's EOS authentication flow to sign in the corresponding Epic account and obtain an authentication session. Depending on the consuming application and its approved scope, derived access could support Epic account services such as Fab account/library functionality.

The exact scope granted to each historical login was not established. The value should not be interpreted as necessarily granting full control of the Epic account, but it was still a usable authentication credential during its short lifetime.

### Remote-use potential

A leaked value could theoretically have been used remotely during its validity window; no local-only property makes a valid exchange code safe to publish.

At the present date, the five-minute lifetime makes successful replay **highly unlikely**.

### Derived sessions and tokens

The inspected entries do not establish:

- whether either code was successfully consumed;
- whether an access or refresh token was derived;
- whether any derived session remains active;
- the exact permissions of any derived session.

Those are separate risks from the expired exchange codes themselves and cannot be measured from these log lines.

### Continued local storage

Keeping the expired codes in local backup logs presents a low current authentication risk, but retaining credential-bearing logs is poor publication hygiene. The logs also contain launch/account metadata that is outside this investigation's scope and should not be published indiscriminately.

### Overall risk

| Risk dimension | Assessment |
|---|---|
| Credential type at creation | Real temporary authentication credential |
| Current replay likelihood | Very low; documented lifetime exceeded by a wide margin |
| Impact if it had been exposed while valid | Potentially significant Epic account/session access within approved scope |
| Evidence of active derived session | Not established |
| Risk of publishing old logs now | Low for code replay, but unnecessary and unsafe disclosure of historical launch data |
| Risk from new values during this investigation | None identified |

## 9. Recommended Remediation

1. **Do not publish the old Git history or the `Saved/` logs.** Use the already planned fresh-history and generated-file exclusion strategy if the owner later approves publication.
2. **Revocation/rotation of these exact exchange codes is not considered necessary for current safety**, because their documented five-minute lifetime has long expired and they are single-use.
3. As a precaution for possible derived sessions, the owner may sign out of Epic Games Launcher and/or use Epic's official account/session controls. This is optional risk hygiene, not evidence that an active session was found.
4. Do not attempt to use or validate the old codes. No such attempt was made during this investigation.
5. Keep `Saved/` ignored and include `AUTH_PASSWORD`, `AUTH_TOKEN`, `SecurityToken`, private-key, and credential-assignment checks in future pre-commit security scans.
6. If local cleanup is desired, close Unreal Editor and handle old logs through a separately approved local log-retention/cleanup decision. This investigation did not delete or edit them.
7. No Aim Trainer source-code change, plugin removal, or new authentication configuration is justified by these expired launcher codes.

## 10. Evidence and Limitations

### Confirmed facts

- Two distinct 32-character values exist in the two historical log files.
- Both are associated with `AUTH_TYPE=exchangecode` and Epic Launcher-compatible startup parameters.
- Epic documents this exact field as a Launcher-provided exchange code.
- EOS documents the type as short-lived and one-time use.
- Epic's current support documentation gives a five-minute lifetime for Launcher exchange codes.
- Fab contains a direct implementation that consumes this field through EOS login.
- Only one historical commit exists, and both files were included in it.
- Current backups contain no additional unique value; the current main log and project configuration do not contain `AUTH_PASSWORD`.

### Assumptions and unknowns

- The exact component that consumed each code is not proven.
- Whether either code was successfully exchanged is unknown.
- Any derived access/refresh-token status is unknown.
- The current editor process command line was inaccessible, so its launch method is inferred only from available logs and process metadata.
- Server-side expiration was not independently queried; the expiry conclusion follows Epic's documented lifetime and the elapsed time.
- The single-commit history cannot show when the values first appeared outside that commit or whether earlier unrecorded values existed.

No credential value, complete credential-bearing command line, or recoverable secret material is included in this report.

## 11. Final Decision Recommendation

The previous `AUTH_PASSWORD` blocker can be reclassified from **“unknown potentially active credential”** to **“two expired Epic Launcher exchange codes retained in historical logs.”**

Recommended owner decision:

- acknowledge that these were real temporary credentials but are now expected to be expired;
- optionally review Epic account sessions if derived-session risk is a concern;
- permit only a fresh-history publication strategy that excludes old history and all `Saved/` data;
- do not publish the old commit or credential-bearing logs under any circumstances.

This investigation does **not** resume GitHub publication and does not authorize deleting the old `.git` directory. A separate owner decision is still required before proceeding.

### Changes caused by the investigation

Only `Docs/AUTH_PASSWORD_INVESTIGATION_REPORT.md` was created. Before this report, Git status had 82 paths (58 modified, 3 deleted, 21 untracked). Creating it adds one untracked path, producing 83 paths (58 modified, 3 deleted, 22 untracked). No source, configuration, log, asset, SaveGame, Git-history, or remote file was changed.
