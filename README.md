# TensorX-Infer
An inference engine built from scratch to understand every layer between AGI-scale models and silicon.

## 愿景
- 目标：一个可运行 Llama/Mixtral 架构的推理引擎，支持张量并行、KV Cache 管理等。
- 长期：探索 Ahead-of-Time 编译与动态调度在 AGI 推理中的边界。

## 模块草图
- **core**: Tensor 数据结构, Device 抽象, Stream 管理
- **ops**: Attention (Flash-style), MLP (Fused GEMM+Activation)
- **cache**: KV Cache 管理器, 显存池
- **executor**: 模型加载, 推理循环, 调度策略
- **python**: Python 绑定 (pybind11)
- **tests**: 单元测试 (GoogleTest + pytest), 对齐测试 (PyTorch 参考)

## 开发路线图
见 [design-notes/](design-notes/) 与里程碑。
