# ARM/A320 additional runtime bodies

**Covers:** 137 additional ledger `RUNTIME` rows for local string/memory and soft-float helpers, prelaunch LZW decompression, GNU C++ RTTI/exception support, and DWARF unwinding.
**Read when:** resolving newly classified A320 compiler/runtime bodies and their no-contract exclusions.
**Read instead:** `arm_a320_platform_bodies.md` for shared rules and other interface families; core delta files for shared-core differences.

## Scope rules and defaults

All 137 rows are `CONFIRMED` native A320 runtime classifications with `—` ARM offsets. A null ARM
offset means no direct ARM counterpart is established, not an absence claim. All rows have ledger
`portable_impact=platform`, are excluded from shared-core delta claims, and have no current portable
consumer contract. `(N/A)` means `N/A; no current portable consumer contract`. Exact names occur only
on the 47 A3-reviewed rows; the other 90 retain their auto-generated body names. Package IDs resolve
through the [Evidence index](arm_a320_body_delta_inventory.md#evidence-index).

| ID | ARM offset | A320 addr | Body | Confidence | Contract mapping | Evidence |
|---|---:|---:|---|---|---|---|
| XBB-782 | — | `0x80a04a30` | A320_CopyNarrowToWideZ | CONFIRMED | (N/A) | A4-P1-001; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-783 | — | `0x80a04ab0` | A320_StrlenLocal | CONFIRMED | (N/A) | A4-P1-002; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-784 | — | `0x80a054f4` | A320_Wcslen | CONFIRMED | (N/A) | A4-P1-003; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-785 | — | `0x80a0551c` | A320_Wcscpy | CONFIRMED | (N/A) | A4-P1-004; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-786 | — | `0x80a0558c` | A320_Wcscat | CONFIRMED | (N/A) | A4-P1-005; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-787 | — | `0x80a0a05c` | A320_MemcpyWrapper | CONFIRMED | (N/A) | A4-P1-006; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-788 | — | `0x80a0a078` | A320_MemcmpWrapper | CONFIRMED | (N/A) | A4-P1-007; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-789 | — | `0x80a0a094` | A320_MemsetWrapper | CONFIRMED | (N/A) | A4-P1-008; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-790 | — | `0x80a0a0fc` | A320_MemmoveWrapper | CONFIRMED | (N/A) | A4-P1-009; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-791 | — | `0x80adb1b0` | A320_MemcmpImpl | CONFIRMED | (N/A) | A4-P1-010; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-792 | — | `0x80adb2a4` | A320_MemcmpAlignedWords | CONFIRMED | (N/A) | A4-P1-011; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-793 | — | `0x80adb45c` | A320_MemcmpUnalignedSourceWords | CONFIRMED | (N/A) | A4-P1-012; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-794 | — | `0x80adb680` | A320_MemmoveImpl | CONFIRMED | (N/A) | A4-P1-013; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-795 | — | `0x80adb774` | A320_MemmoveBackwardAlignedWords | CONFIRMED | (N/A) | A4-P1-014; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-796 | — | `0x80adb890` | A320_MemmoveBackwardUnalignedSourceWords | CONFIRMED | (N/A) | A4-P1-015; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-797 | — | `0x80adb9a0` | A320_Strcmp | CONFIRMED | (N/A) | A4-P1-016; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-798 | — | `0x80adb9d0` | __mulsf3 | CONFIRMED | (N/A) | A4-P1-017; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-799 | — | `0x80adbbc0` | __divsf3 | CONFIRMED | (N/A) | A4-P1-018; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-800 | — | `0x80adbd30` | __cmpsf2 | CONFIRMED | (N/A) | A4-P1-019; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-801 | — | `0x80adbdc0` | __floatsisf | CONFIRMED | (N/A) | A4-P1-020; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-802 | — | `0x80adbe80` | __fixsfsi | CONFIRMED | (N/A) | A4-P1-021; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-803 | — | `0x80adbf20` | A320_SoftDoubleAddParts | CONFIRMED | (N/A) | A4-P1-022; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-804 | — | `0x80adc280` | __adddf3 | CONFIRMED | (N/A) | A4-P1-023; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-805 | — | `0x80adc2e8` | __subdf3 | CONFIRMED | (N/A) | A4-P1-024; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-806 | — | `0x80adc360` | __muldf3 | CONFIRMED | (N/A) | A4-P1-025; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-807 | — | `0x80adc6f0` | __floatsidf | CONFIRMED | (N/A) | A4-P1-026; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-808 | — | `0x80adc7e0` | __fixdfsi | CONFIRMED | (N/A) | A4-P1-027; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-809 | — | `0x80adc8c0` | __negdf2 | CONFIRMED | (N/A) | A4-P1-028; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-810 | — | `0x80ae0710` | A320_SoftFloatPack | CONFIRMED | (N/A) | A4-P1-029; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-811 | — | `0x80ae0880` | A320_SoftFloatUnpack | CONFIRMED | (N/A) | A4-P1-030; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-812 | — | `0x80ae0950` | A320_SoftFloatCompareParts | CONFIRMED | (N/A) | A4-P1-031; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-813 | — | `0x80ae0a90` | A320_SoftDoublePack | CONFIRMED | (N/A) | A4-P1-032; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-814 | — | `0x80ae0d30` | A320_SoftDoubleUnpack | CONFIRMED | (N/A) | A4-P1-033; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-815 | — | `0x80ae0e50` | A320_MemcpyImpl | CONFIRMED | (N/A) | A4-P1-034; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-816 | — | `0x80ae1070` | A320_MemsetImpl | CONFIRMED | (N/A) | A4-P1-035; `A4/P1`; `A3/P1_RUNTIME` |
| XBB-817 | — | `0x80ad6c10` | A320_LzwReadCode | CONFIRMED | (N/A) | A4-P1B-001; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-818 | — | `0x80ad6cc0` | A320_LzwIsCodeDefined | CONFIRMED | (N/A) | A4-P1B-002; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-819 | — | `0x80ad6cd4` | A320_LzwGetRootValue | CONFIRMED | (N/A) | A4-P1B-003; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-820 | — | `0x80ad6d2c` | A320_LzwAddDictionaryEntry | CONFIRMED | (N/A) | A4-P1B-004; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-821 | — | `0x80ad6e24` | A320_LzwEmitCodeString | CONFIRMED | (N/A) | A4-P1B-005; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-822 | — | `0x80ad725c` | A320_LzwDecompressStream | CONFIRMED | (N/A) | A4-P1B-006; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-826 | — | `0x80ad8aa0` | FUN_80ad8aa0 | CONFIRMED | (N/A) | A4-P1B-010; `A4/P1B` |
| XBB-827 | — | `0x80ad8b54` | FUN_80ad8b54 | CONFIRMED | (N/A) | A4-P1B-011; `A4/P1B` |
| XBB-828 | — | `0x80ad8be4` | FUN_80ad8be4 | CONFIRMED | (N/A) | A4-P1B-012; `A4/P1B` |
| XBB-829 | — | `0x80ad8c4c` | FUN_80ad8c4c | CONFIRMED | (N/A) | A4-P1B-013; `A4/P1B` |
| XBB-830 | — | `0x80ad8ca4` | FUN_80ad8ca4 | CONFIRMED | (N/A) | A4-P1B-014; `A4/P1B` |
| XBB-831 | — | `0x80ad8d34` | FUN_80ad8d34 | CONFIRMED | (N/A) | A4-P1B-015; `A4/P1B` |
| XBB-832 | — | `0x80ad8dc4` | FUN_80ad8dc4 | CONFIRMED | (N/A) | A4-P1B-016; `A4/P1B` |
| XBB-833 | — | `0x80ad8dfc` | FUN_80ad8dfc | CONFIRMED | (N/A) | A4-P1B-017; `A4/P1B` |
| XBB-834 | — | `0x80ad8ee8` | FUN_80ad8ee8 | CONFIRMED | (N/A) | A4-P1B-018; `A4/P1B` |
| XBB-835 | — | `0x80ad9708` | FUN_80ad9708 | CONFIRMED | (N/A) | A4-P1B-019; `A4/P1B` |
| XBB-836 | — | `0x80ad973c` | FUN_80ad973c | CONFIRMED | (N/A) | A4-P1B-020; `A4/P1B` |
| XBB-837 | — | `0x80ad9bd0` | FUN_80ad9bd0 | CONFIRMED | (N/A) | A4-P1B-021; `A4/P1B` |
| XBB-838 | — | `0x80ad9cdc` | FUN_80ad9cdc | CONFIRMED | (N/A) | A4-P1B-022; `A4/P1B` |
| XBB-839 | — | `0x80ad9db0` | FUN_80ad9db0 | CONFIRMED | (N/A) | A4-P1B-023; `A4/P1B` |
| XBB-840 | — | `0x80ad9e64` | FUN_80ad9e64 | CONFIRMED | (N/A) | A4-P1B-024; `A4/P1B` |
| XBB-841 | — | `0x80ad9e9c` | FUN_80ad9e9c | CONFIRMED | (N/A) | A4-P1B-025; `A4/P1B` |
| XBB-842 | — | `0x80ad9ec0` | FUN_80ad9ec0 | CONFIRMED | (N/A) | A4-P1B-026; `A4/P1B` |
| XBB-843 | — | `0x80ad9f30` | FUN_80ad9f30 | CONFIRMED | (N/A) | A4-P1B-027; `A4/P1B` |
| XBB-844 | — | `0x80ad9fd8` | A320_UnwindReadUleb128 | CONFIRMED | (N/A) | A4-P1B-028; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-845 | — | `0x80ada00c` | A320_UnwindReadSleb128 | CONFIRMED | (N/A) | A4-P1B-029; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-846 | — | `0x80ada064` | FUN_80ada064 | CONFIRMED | (N/A) | A4-P1B-030; `A4/P1B` |
| XBB-847 | — | `0x80ada1bc` | FUN_80ada1bc | CONFIRMED | (N/A) | A4-P1B-031; `A4/P1B` |
| XBB-848 | — | `0x80ada2c0` | FUN_80ada2c0 | CONFIRMED | (N/A) | A4-P1B-032; `A4/P1B` |
| XBB-849 | — | `0x80ada318` | FUN_80ada318 | CONFIRMED | (N/A) | A4-P1B-033; `A4/P1B` |
| XBB-850 | — | `0x80ada3c0` | FUN_80ada3c0 | CONFIRMED | (N/A) | A4-P1B-034; `A4/P1B` |
| XBB-851 | — | `0x80ada450` | FUN_80ada450 | CONFIRMED | (N/A) | A4-P1B-035; `A4/P1B` |
| XBB-852 | — | `0x80ada484` | FUN_80ada484 | CONFIRMED | (N/A) | A4-P1B-036; `A4/P1B` |
| XBB-853 | — | `0x80ada9d0` | FUN_80ada9d0 | CONFIRMED | (N/A) | A4-P1B-037; `A4/P1B` |
| XBB-854 | — | `0x80adaad0` | FUN_80adaad0 | CONFIRMED | (N/A) | A4-P1B-038; `A4/P1B` |
| XBB-855 | — | `0x80adaaf8` | FUN_80adaaf8 | CONFIRMED | (N/A) | A4-P1B-039; `A4/P1B` |
| XBB-856 | — | `0x80adab10` | FUN_80adab10 | CONFIRMED | (N/A) | A4-P1B-040; `A4/P1B` |
| XBB-857 | — | `0x80adab28` | FUN_80adab28 | CONFIRMED | (N/A) | A4-P1B-041; `A4/P1B` |
| XBB-858 | — | `0x80adab5c` | FUN_80adab5c | CONFIRMED | (N/A) | A4-P1B-042; `A4/P1B` |
| XBB-859 | — | `0x80adab80` | FUN_80adab80 | CONFIRMED | (N/A) | A4-P1B-043; `A4/P1B` |
| XBB-860 | — | `0x80adabdc` | FUN_80adabdc | CONFIRMED | (N/A) | A4-P1B-044; `A4/P1B` |
| XBB-861 | — | `0x80adac64` | FUN_80adac64 | CONFIRMED | (N/A) | A4-P1B-045; `A4/P1B` |
| XBB-862 | — | `0x80adad54` | FUN_80adad54 | CONFIRMED | (N/A) | A4-P1B-046; `A4/P1B` |
| XBB-863 | — | `0x80adad90` | FUN_80adad90 | CONFIRMED | (N/A) | A4-P1B-047; `A4/P1B` |
| XBB-864 | — | `0x80adae40` | FUN_80adae40 | CONFIRMED | (N/A) | A4-P1B-048; `A4/P1B` |
| XBB-865 | — | `0x80adaf30` | FUN_80adaf30 | CONFIRMED | (N/A) | A4-P1B-049; `A4/P1B` |
| XBB-866 | — | `0x80adaf70` | FUN_80adaf70 | CONFIRMED | (N/A) | A4-P1B-050; `A4/P1B` |
| XBB-867 | — | `0x80adafa8` | FUN_80adafa8 | CONFIRMED | (N/A) | A4-P1B-051; `A4/P1B` |
| XBB-868 | — | `0x80adb018` | FUN_80adb018 | CONFIRMED | (N/A) | A4-P1B-052; `A4/P1B` |
| XBB-869 | — | `0x80adb05c` | FUN_80adb05c | CONFIRMED | (N/A) | A4-P1B-053; `A4/P1B` |
| XBB-870 | — | `0x80adc910` | FUN_80adc910 | CONFIRMED | (N/A) | A4-P1B-054; `A4/P1B` |
| XBB-871 | — | `0x80adc980` | FUN_80adc980 | CONFIRMED | (N/A) | A4-P1B-055; `A4/P1B` |
| XBB-872 | — | `0x80adca28` | A320_UnwindReadUleb128Duplicate1 | CONFIRMED | (N/A) | A4-P1B-056; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-873 | — | `0x80adca5c` | A320_UnwindReadSleb128Duplicate1 | CONFIRMED | (N/A) | A4-P1B-057; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-874 | — | `0x80adcab4` | FUN_80adcab4 | CONFIRMED | (N/A) | A4-P1B-058; `A4/P1B` |
| XBB-875 | — | `0x80adcc18` | FUN_80adcc18 | CONFIRMED | (N/A) | A4-P1B-059; `A4/P1B` |
| XBB-876 | — | `0x80adcc24` | FUN_80adcc24 | CONFIRMED | (N/A) | A4-P1B-060; `A4/P1B` |
| XBB-877 | — | `0x80adcc30` | FUN_80adcc30 | CONFIRMED | (N/A) | A4-P1B-061; `A4/P1B` |
| XBB-878 | — | `0x80adcc60` | FUN_80adcc60 | CONFIRMED | (N/A) | A4-P1B-062; `A4/P1B` |
| XBB-879 | — | `0x80adcc6c` | FUN_80adcc6c | CONFIRMED | (N/A) | A4-P1B-063; `A4/P1B` |
| XBB-880 | — | `0x80adcc78` | FUN_80adcc78 | CONFIRMED | (N/A) | A4-P1B-064; `A4/P1B` |
| XBB-881 | — | `0x80adce24` | FUN_80adce24 | CONFIRMED | (N/A) | A4-P1B-065; `A4/P1B` |
| XBB-882 | — | `0x80add348` | FUN_80add348 | CONFIRMED | (N/A) | A4-P1B-066; `A4/P1B` |
| XBB-883 | — | `0x80add860` | FUN_80add860 | CONFIRMED | (N/A) | A4-P1B-067; `A4/P1B` |
| XBB-884 | — | `0x80addadc` | FUN_80addadc | CONFIRMED | (N/A) | A4-P1B-068; `A4/P1B` |
| XBB-885 | — | `0x80addc88` | FUN_80addc88 | CONFIRMED | (N/A) | A4-P1B-069; `A4/P1B` |
| XBB-886 | — | `0x80addcd8` | FUN_80addcd8 | CONFIRMED | (N/A) | A4-P1B-070; `A4/P1B` |
| XBB-887 | — | `0x80addd84` | FUN_80addd84 | CONFIRMED | (N/A) | A4-P1B-071; `A4/P1B` |
| XBB-888 | — | `0x80ade154` | FUN_80ade154 | CONFIRMED | (N/A) | A4-P1B-072; `A4/P1B` |
| XBB-889 | — | `0x80ade224` | FUN_80ade224 | CONFIRMED | (N/A) | A4-P1B-073; `A4/P1B` |
| XBB-890 | — | `0x80ade3f8` | FUN_80ade3f8 | CONFIRMED | (N/A) | A4-P1B-074; `A4/P1B` |
| XBB-891 | — | `0x80ade62c` | FUN_80ade62c | CONFIRMED | (N/A) | A4-P1B-075; `A4/P1B` |
| XBB-892 | — | `0x80ade758` | FUN_80ade758 | CONFIRMED | (N/A) | A4-P1B-076; `A4/P1B` |
| XBB-893 | — | `0x80ade874` | FUN_80ade874 | CONFIRMED | (N/A) | A4-P1B-077; `A4/P1B` |
| XBB-894 | — | `0x80ade9a8` | FUN_80ade9a8 | CONFIRMED | (N/A) | A4-P1B-078; `A4/P1B` |
| XBB-895 | — | `0x80ade9bc` | FUN_80ade9bc | CONFIRMED | (N/A) | A4-P1B-079; `A4/P1B` |
| XBB-896 | — | `0x80ade9c8` | FUN_80ade9c8 | CONFIRMED | (N/A) | A4-P1B-080; `A4/P1B` |
| XBB-897 | — | `0x80adeca0` | FUN_80adeca0 | CONFIRMED | (N/A) | A4-P1B-081; `A4/P1B` |
| XBB-898 | — | `0x80aded10` | A320_UnwindReadUleb128Duplicate2 | CONFIRMED | (N/A) | A4-P1B-082; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-899 | — | `0x80aded44` | A320_UnwindReadSleb128Duplicate2 | CONFIRMED | (N/A) | A4-P1B-083; `A4/P1B`; `A3/P1B_RUNTIME` |
| XBB-900 | — | `0x80aded9c` | FUN_80aded9c | CONFIRMED | (N/A) | A4-P1B-084; `A4/P1B` |
| XBB-901 | — | `0x80adeef4` | FUN_80adeef4 | CONFIRMED | (N/A) | A4-P1B-085; `A4/P1B` |
| XBB-902 | — | `0x80adefa0` | FUN_80adefa0 | CONFIRMED | (N/A) | A4-P1B-086; `A4/P1B` |
| XBB-903 | — | `0x80adefc4` | FUN_80adefc4 | CONFIRMED | (N/A) | A4-P1B-087; `A4/P1B` |
| XBB-904 | — | `0x80adf010` | FUN_80adf010 | CONFIRMED | (N/A) | A4-P1B-088; `A4/P1B` |
| XBB-905 | — | `0x80adf0b4` | FUN_80adf0b4 | CONFIRMED | (N/A) | A4-P1B-089; `A4/P1B` |
| XBB-906 | — | `0x80adf0d8` | FUN_80adf0d8 | CONFIRMED | (N/A) | A4-P1B-090; `A4/P1B` |
| XBB-907 | — | `0x80adf10c` | FUN_80adf10c | CONFIRMED | (N/A) | A4-P1B-091; `A4/P1B` |
| XBB-908 | — | `0x80adf288` | FUN_80adf288 | CONFIRMED | (N/A) | A4-P1B-092; `A4/P1B` |
| XBB-909 | — | `0x80adf2a8` | FUN_80adf2a8 | CONFIRMED | (N/A) | A4-P1B-093; `A4/P1B` |
| XBB-910 | — | `0x80adf2e8` | FUN_80adf2e8 | CONFIRMED | (N/A) | A4-P1B-094; `A4/P1B` |
| XBB-911 | — | `0x80adf364` | FUN_80adf364 | CONFIRMED | (N/A) | A4-P1B-095; `A4/P1B` |
| XBB-912 | — | `0x80adf474` | FUN_80adf474 | CONFIRMED | (N/A) | A4-P1B-096; `A4/P1B` |
| XBB-913 | — | `0x80adf530` | FUN_80adf530 | CONFIRMED | (N/A) | A4-P1B-097; `A4/P1B` |
| XBB-914 | — | `0x80adf60c` | FUN_80adf60c | CONFIRMED | (N/A) | A4-P1B-098; `A4/P1B` |
| XBB-915 | — | `0x80adf8bc` | FUN_80adf8bc | CONFIRMED | (N/A) | A4-P1B-099; `A4/P1B` |
| XBB-916 | — | `0x80adfa30` | FUN_80adfa30 | CONFIRMED | (N/A) | A4-P1B-100; `A4/P1B` |
| XBB-917 | — | `0x80adfbbc` | FUN_80adfbbc | CONFIRMED | (N/A) | A4-P1B-101; `A4/P1B` |
| XBB-918 | — | `0x80adfd64` | FUN_80adfd64 | CONFIRMED | (N/A) | A4-P1B-102; `A4/P1B` |
| XBB-919 | — | `0x80ae0078` | FUN_80ae0078 | CONFIRMED | (N/A) | A4-P1B-103; `A4/P1B` |
| XBB-920 | — | `0x80ae0274` | FUN_80ae0274 | CONFIRMED | (N/A) | A4-P1B-104; `A4/P1B` |
| XBB-921 | — | `0x80ae05ac` | FUN_80ae05ac | CONFIRMED | (N/A) | A4-P1B-105; `A4/P1B` |
