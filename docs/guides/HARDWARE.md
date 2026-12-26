# Hardware guide — build a PC to sell with infinit OS

**Audience:** someone assembling a home / office / couch machine that ships **infinit OS** instead of Windows or a licensed Linux OEM stack, and wants **no per-unit OS licensing fees** on the software side.

**Honesty labels**

| Label | Meaning |
|-------|---------|
| **As built** | Matches what this tree boots today (BIOS/MBR → x86-64 long mode, AHCI, etc.) |
| **Guidance** | Practical buying advice; not a certified hardware list |

infinit OS is a **64-bit x86 freestanding** system. It is **not** ARM, not RISC-V, not Apple Silicon, and not a Linux distro. You still **buy** CPUs, boards, and RAM from normal vendors like anyone else.

**This is not legal advice.** Laws differ by country. Before you sell, talk to a lawyer in your market about product safety, radio/EMC rules, taxes, and warranties.

---

## Selling it as *your* computer (Guidance)

Yes — you can sell a machine **as your own computer product** (your brand on the case, your store listing, your support). That is the normal **system builder** model: you assemble (or reimage) commodity parts and sell the finished PC under **your** name.

### Who may ship infinit OS on those PCs

Read root [`LICENSE`](../../LICENSE). In short:

| Who | May sell PCs with infinit OS preinstalled? |
|-----|-----------------------------------------------|
| **You (the author / rights holder)** | **Yes** — you own the OS. You may distribute it on hardware you sell, under your computer brand. |
| **Anyone else** | **Only with your explicit written authorization.** The license forbids commercial distribution, rebranding the OS as someone else’s work, or selling the OS without your OK. |

So: **your computer brand + infinit OS inside** is fine when **you** are the one shipping it. A random reseller may not clone that and sell “infinit boxes” unless you authorize them in writing.

### What “my own computer” means in practice

**You own / control**

- The **product name** (e.g. your company + model): case badge, box, website, invoice  
- The **software image** (infinit OS), docs, and support you provide  
- The **assembly** (which parts you chose, how you imaged the disk)

**You do *not* invent or re-trademark**

- The **CPU die** (it stays an AMD Ryzen / Intel Celeron, etc.)  
- The **motherboard maker’s** trademarks as if the whole PC were a Dell/HP/Lenovo  
- Someone else’s logo on the front bezel  

Honest labeling example:

> **Acme Home PC 1** — runs **infinit OS**. CPU: AMD Athlon 3000G. Board: ASRock ….  

That is still **your** computer for sale. Parts brands on the spec sheet are normal and expected.

### Do this (clean path)

1. Form whatever business identity you need in your place (DBA, LLC, etc.).  
2. Buy **retail / whitebox** CPUs, boards, RAM, SSDs, cases (or barebones mini-PCs).  
3. Put **your** name on the case/box/listing — not “Dell refurbished pretending to be new Dell.”  
4. Install **infinit OS** yourself (author distribution).  
5. Include a short **spec sheet**: your model name, infinit OS, CPU type, RAM, storage, ports.  
6. Include a **warranty** you actually offer (parts/labor days), in plain words.  
7. For the US market: assembled PCs that are marketed as systems generally need **FCC Supplier’s Declaration of Conformity (SDoC)** paperwork/labels when you use already-authorized boards/PSUs and follow their install instructions ([47 CFR § 15.102](https://www.law.cornell.edu/cfr/text/47/15.102) style rules). Prefer **pre-certified** mini-PC / board + PSU combos and keep their compliance docs.  
8. Wireless keyboard: prefer a **pre-certified 2.4 GHz USB dongle** keyboard sold as its own accessory (or bundle a retail certified keyboard). Do not design your own radio without certification.  
9. Same idea in the EU/UK: **CE** (and UKCA where required) for placing equipment on the market — often easier when you start from a CE-marked mini-PC barebone and document the build.  
10. Keep receipts for every part (proves lawful purchase; helps first-sale / exhaustion arguments for the components you resell inside your system).

### Do not do this

- Strip another OEM’s nameplate and sell it as a **new** “Dell/HP” under their trademark.  
- Claim you **designed the Ryzen/Intel silicon**.  
- Rebrand **infinit OS** as a fake third-party OS name that hides authorship (license §3.3) — your **computer** brand is fine; the OS attribution stays honest unless you change the license in writing.  
- Ship a custom Wi‑Fi/Bluetooth radio you designed without the right radio approvals.  
- Promise “no regulations apply” — product safety and EMC still can.

### Simple business story you can use

> I sell **my** home/office computers. Inside are standard AMD/Intel parts I bought. They run **infinit OS**, which I make. There is **no Windows license** on the machine. Support and warranty come from **me**.

That is the legal shape of “sell it as my own computer” for a rights-holding builder.

---

## What the OS needs (as built)

| Need | Detail |
|------|--------|
| CPU | **x86-64** with **long mode** (almost every 64-bit Intel/AMD desktop/laptop chip since ~2004–2006) |
| Firmware | **BIOS or CSM/legacy boot** so the MBR path works (`BIOS → MBR → entry.S → long mode`) |
| Disk | **AHCI** SATA (or AHCI-compatible controller the kernel already probes) |
| Display | VGA text + simple VBE/DISPI-style framebuffer path used in QEMU/house |
| Input | PS/2 and/or **USB UHCI** (mouse path exists; keyboard often via BIOS USB legacy) |
| Net (optional) | PCI NIC in the family the guest already drives (RTL8139-class in QEMU; real boards vary) |
| Sound (optional) | AC97-class where enabled |

**Guidance:** Prefer boards that still offer **Legacy boot / CSM** or a real BIOS. Pure UEFI-only boards need more work than this tree ships today.

**Not targets (today):** ARM Cortex, Apple M-series, RISC-V, POWER, pure UEFI-only tablets, phones.

---

## CPU types that can run it (list)

All of the following are **x86-64** families that can enter long mode. For a sellable appliance, prefer **low power, cheap boards, quiet, HDMI out**, and **CSM/BIOS**.

### A — Best “sell a home box” class (Guidance)

Quiet living-room / office / couch machines: low watts, often fanless or near-fanless, HDMI, USB for a wireless keyboard dongle.

| CPU type / family | Why it fits |
|-------------------|-------------|
| **AMD Athlon 3000G / 200GE** (Zen, AM4) | Cheap 64-bit APU, HDMI graphics, easy AM4 boards with CSM on many BIOSes |
| **AMD Ryzen 3 / 5 G-series APUs** (e.g. 2200G, 3200G, 5600G) | Same idea, stronger; still one-chip CPU+GPU for a simple box |
| **AMD Ryzen Embedded / V-series** (V1000/V2000 class) | Industrial/mini-PC boards aimed at appliances; often long availability |
| **Intel Celeron / Pentium Gold** (Coffee Lake / Comet Lake era, e.g. G4900, G5400) | Low cost office boxes; many OEM boards keep legacy options |
| **Intel Celeron N / J series** (Gemini Lake / Jasper Lake, e.g. N5095, J4125) | Mini-PCs and stick-style boards; good for couch HDMI + USB keyboard |
| **Intel Atom / Celeron Bay Trail → Apollo Lake** (J1900, N3350, etc.) | Very common in cheap mini-PCs; 64-bit; watch for UEFI-only firmware |
| **AMD EPYC Embedded / Ryzen Embedded** (when you need longevity) | Higher cost; useful if you sell a product for years |

### B — Mainstream desktop chips (as built capable)

Fine if the board boots legacy/CSM and has AHCI.

| CPU type / family | Notes |
|-------------------|--------|
| **AMD Ryzen 1000–5000** (Zen–Zen3, AM4) | Excellent; pair with APU or a cheap GPU only if you need HDMI and the board has no iGPU |
| **AMD Ryzen 7000+ (AM5)** | Works in principle (x86-64); **Guidance:** many AM5 boards are UEFI-first — check CSM/legacy |
| **Intel Core i3/i5/i7** (Core 2 era through modern, 64-bit SKUs) | Any **64-bit** Core with long mode; prefer generations where BIOS/CSM is easy |
| **Intel Xeon E3 / E-series** (desktop chipsets) | Workstation mini-towers; overkill for couch, fine for office |

### C — Older surplus (cheap builds, Guidance)

Good for prototypes and low-cost SKUs if you can still find parts.

| CPU type / family | Notes |
|-------------------|--------|
| **AMD Phenom II / Athlon II** (AM3(+)) | 64-bit long mode; aging but often BIOS-friendly |
| **AMD FX** (Bulldozer/Piledriver, AM3+) | 64-bit; power-hungry |
| **Intel Core 2 Duo/Quad** (with **64-bit** EM64T SKUs) | Early long mode; verify the exact SKU is 64-bit |
| **Intel 1st–4th gen Core** (Nehalem → Haswell) | Abundant used office PCs; often perfect “wipe Windows, ship infinit” donors |

### D — Avoid for this OS product (today)

| Type | Why |
|------|-----|
| **ARM** (Pi, RK, Snapdragon, Apple) | Wrong ISA; infinit OS is x86-64 |
| **RISC-V** boards | Wrong ISA |
| **32-bit-only x86** | No long mode |
| **UEFI-only tablets / Convertibles with no CSM** | MBR path not the supported story yet |
| **ChromeOS-locked / vendor-locked firmware** | Hard to boot a third-party MBR OS |

---

## “No licensing fees for the hardware” — what that means

**As built / business Guidance:**

1. **infinit OS** — you ship your own OS. There is **no Windows OEM COA** and no Microsoft per-system fee for infinit itself.
2. **CPU / motherboard** — you **purchase** AMD or Intel parts (or whole mini-PCs). That is a normal parts cost, not an OS royalty. Neither AMD nor Intel charges you a separate “permission fee” to put a third-party OS on a PC you built from their CPUs.
3. **What you still pay for** — RAM, SSD/HDD, PSU, case, wireless keyboard, HDMI cable, electricity, shipping, and any **trademarks/patents** that apply to products you sell in your country (normal product law, not “Windows tax”).
4. **What to avoid if you want a clean “no OS license” pitch** — do not bundle Windows, macOS, or a commercial Linux OEM subscription unless you intend to pay those. Ship infinit OS + your docs.
5. **ARM SoC custom designs** — often involve **SoC vendor licensing** and NDA BSPs. That is a different business; this OS is aimed at **commodity x86-64 PCs** you can buy retail.

**Short pitch for buyers:** *My computer (my brand). x86-64 mini-PC or AM4/Intel mini-tower, infinit OS preinstalled, no Windows license required.*

See **Selling it as *your* computer** above for branding vs parts trademarks and who may distribute the OS.

---

## Wireless keyboard for home / office / couch (Guidance)

infinit’s input path is built around **PC keyboard** semantics (PS/2-style and USB UHCI status in-tree). For couch use:

| Approach | Recommendation |
|----------|----------------|
| **2.4 GHz USB dongle keyboard** (Logitech-style, generic Amazon) | Easiest: plug dongle into USB. Prefer keyboards that work in **BIOS setup** (USB legacy) so they work before/without fancy HID stacks |
| **USB wireless + separate mouse dongle** | Same rule — test at firmware screen |
| **Bluetooth keyboards** | Only if the board’s firmware/OS stack supports them; **Guidance:** prefer 2.4 GHz USB dongle for reliability with a small custom OS |
| **RF living-room keyboards with trackpad** | Great for couch; verify USB boot keyboard support |

**Buy checklist for the keyboard**

- Works in BIOS/UEFI setup screen (proves USB legacy/HID basic path)
- USB-A dongle (avoid Bluetooth-only for v1 product)
- Quiet keys for office; rechargeable or AAA for couch
- US or your market layout

**On the Infinit side:** after boot, if USB keyboard is dead but PS/2 works, use a PS/2 keyboard for bring-up, or enable USB legacy in firmware. Manual trouble note: *No keyboard → PS/2 init; USB UHCI; BIOS USB legacy.*

---

## Example machines to sell (Guidance kits)

### 1) Couch / TV box

- CPU: **Intel N5095 / J4125 mini-PC** or **AMD 3000G** ITX  
- 8 GB RAM, 64–128 GB SSD  
- HDMI to TV  
- Wireless USB keyboard with trackpad  
- Preinstall infinit OS image; sticker: no Windows license  

### 2) Home office desk

- CPU: **Ryzen 5 5600G** or **Intel i3 + iGPU board** with CSM  
- 16 GB RAM, 256 GB SSD  
- Normal USB wireless keyboard + mouse  
- Optional Ethernet (Realtek) — test under infinit net stack  

### 3) Ultra-cheap prototype / donor

- Used **Haswell / Skylake SFF office PC** (Dell/HP/Lenovo)  
- Enable legacy boot, AHCI mode  
- Wipe disk, install infinit, ship with wireless keyboard  

---

## Firmware and disk settings (do this on every unit)

1. Boot mode: **Legacy** or **CSM enabled**  
2. Storage: **AHCI** (not RAID “Intel RST only”)  
3. USB: **USB legacy / USB keyboard support** on  
4. Secure Boot: **off** for v1 products  
5. Test: boot infinit → login → `ruby` → type with the wireless keyboard → `display` if using InfinitLink  

---

## CPU list (one-page cheat sheet)

**Prefer for sellable home/office/couch boxes**

1. AMD Athlon / Ryzen **G-series APUs** (AM4)  
2. AMD Ryzen Embedded / V-series mini-ITX boards  
3. Intel **Celeron / Pentium** desktop (G-series) with iGPU  
4. Intel **N / J** mini-PC SoCs (Gemini/Jasper Lake class)  
5. Used **4th–8th gen Intel SFF** office PCs (donor fleet)  

**Also fine:** any other **64-bit Intel/AMD** CPU on a board that still does **BIOS/CSM + AHCI + USB legacy**.

**Skip for now:** ARM, RISC-V, Apple, 32-bit-only x86, UEFI-locked tablets.

---

## Related

- Boot path: [`BOOT-GUIDE.md`](BOOT-GUIDE.md)  
- Remote control of a unit: [`REMOTE.md`](REMOTE.md)  
- User manual trouble: keyboard / AHCI notes in [`USER-MANUAL.md`](../USER-MANUAL.md) Part XV  

**Legal note (Guidance):** This document is engineering buying advice for infinit OS hardware. It is not tax, export, or trademark legal advice. Confirm local rules before selling computers in your market.
