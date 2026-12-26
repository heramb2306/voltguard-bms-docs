# VoltGuard BMS CAN Interface SDK — Docs-as-Code Portfolio

[![Live Docs](https://img.shields.io/badge/docs-live%20portal-teal?style=for-the-badge)](https://heramb2306.github.io/voltguard-bms-docs/)
[![Built with MkDocs](https://img.shields.io/badge/MkDocs-Material-indigo?style=for-the-badge)](https://squidfunk.github.io/mkdocs-material/)
[![API Reference](https://img.shields.io/badge/Doxygen-v1.15.0-blue?style=for-the-badge)](https://heramb2306.github.io/voltguard-bms-docs/api/)

**Live Documentation Portal:** [https://heramb2306.github.io/voltguard-bms-docs/](https://heramb2306.github.io/voltguard-bms-docs/)

This repository demonstrates a production-style **Docs-as-Code** workflow for embedded automotive software—combining developer guides, architecture diagrams, CAN signal matrices, ASPICE/ISO 29119 verification artifacts, and automated Doxygen C API generation via GitHub Actions.

## What's Inside

- **Overview & Quickstart:** Integration guide and C99 snippet for `bms_can_if.h`
- **System Architecture:** Mermaid.js layered architecture flowchart & over-temperature safe-state sequence diagram
- **CAN 2.0B Protocol Reference:** Signal table for frame `0x201` (`BMS_CAN_ID_PACK_STATUS`) including E2E CRC-8 and alive counter
- **Verification & Compliance (Sample 2):**
  - **Software Test Specification (`VG-STS-001`):** ASPICE SWE.4 / ISO 29119-3 unit & boundary test cases (`TC-BMS-001`–`TC-BMS-008`)
  - **Requirements Traceability Matrix (`VG-RTM-001`):** Bi-directional mapping from requirements to C symbols and test IDs
- **C API Reference:** Auto-generated Doxygen HTML documentation compiled on every push to `main`

## Tech Stack

- **Authoring:** Markdown + Mermaid.js
- **Static Site Generator:** MkDocs Material
- **API Parsing:** Doxygen
- **CI/CD & Hosting:** GitHub Actions → GitHub Pages

## Consulting & Collaboration

Need clean API documentation, CAN/UDS protocol manuals, or ASPICE SWE.4 test specifications & RTM built directly into your Git repo?

- **Author:** Heramb Dipak Kulkarni
- **Email:** [herambkulkarni92@gmail.com](mailto:herambkulkarni92@gmail.com)
- **Mobile:** +91 9552488071
