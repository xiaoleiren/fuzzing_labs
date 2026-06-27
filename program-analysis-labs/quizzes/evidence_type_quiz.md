# Evidence-Type Quiz Template

Use the same questions before Module A and after Module C. Randomize option order.

1. A fuzzer finds a crashing input. What does this prove?
   - A. The program has at least one failing execution.
   - B. The program is exploitable.
   - C. The program has no other bugs.
   - D. The fuzzer is complete.

2. A coverage report reaches 80% branch coverage. What does this not prove?
   - A. Some branches were exercised.
   - B. The program is correct.
   - C. The fuzzer explored part of the input space.
   - D. Coverage can guide further testing.

3. An ASan trace points to a line containing `memcpy`. What should a root-cause explanation include?
   - A. Only the top stack frame.
   - B. The source of attacker-controlled length and the missing invariant check.
   - C. Only the sanitizer category.
   - D. A claim that the program is exploitable.

4. CBMC reports success with input length <=64 and unwind <=20. Which claim is supported?
   - A. The property holds under those assumptions.
   - B. The program is safe for all inputs.
   - C. The fuzzer is unnecessary.
   - D. All crashes are false positives.

5. Which pairing is correct?
   - A. Fuzzing gives empirical existence evidence; bounded checking gives assumption-bound evidence.
   - B. Fuzzing proves absence of bugs; bounded checking finds only crashes.
   - C. Sanitizers prove program correctness.
   - D. Coverage and correctness are equivalent.

6. Are all crashes exploitable vulnerabilities?
   - A. No; exploitability requires additional reasoning about reachability, control, and impact.
   - B. Yes; any crash is remote code execution.
   - C. Yes; ASan only reports vulnerabilities.
   - D. No; crashes never matter.
