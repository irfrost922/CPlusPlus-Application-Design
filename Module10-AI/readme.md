AI system researched: TensorFlow
TensorFlow is an open-source machine-learning platform that provides both Python and C++ APIs. GitHub Its C++ Session API can load and execute computational graphs, while its runtime contains CPU/GPU infrastructure, kernels, tensor handling, and concurrent work queues. GitHub

C++ contributes:
- Fast execution of computationally expensive operations
- Direct memory and hardware-device management
- Optimized CPU and GPU kernels
- Predictable performance for production applications
- Integration with other compiled applications
Performance feature added
I added Fast Dataset Summary as menu option 9. It calculates:
- Average daily usage
- Highest-usage participant
- Most common platform
- Number of records processed
The function scans the dynamically allocated record array once and uses an unordered_map to count platforms. Its runtime is O(n), so it scales linearly as records are added.

Example output:
=== FAST DATASET SUMMARY ===
Records processed: 8
Average daily usage: 6.50 hours
Highest usage: P0002 (8.00 hours)
Most common platform: Instagram (3 record(s))
Performance: one array scan, O(n) time.
