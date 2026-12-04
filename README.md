# WCDuoStyle

> Fork 说明：本仓库基于 [5hux1n/WCDuoStyle](https://github.com/5hux1n/WCDuoStyle) 1.3.0（MIT），由小汉堡维护。1.3.1 改动：
>
> - 微信版本门禁：高于已验证版本 8.0.81 时进入保守模式，停用依赖精确几何的输入栏按钮排位启发式，其余签名校验通过的钩子照常安装
> - 钩子签名校验升级为全参数校验（此前多参数方法只验参数个数），整数编码按位宽归一化
> - 新增设置页（装有老猫插件收纳时出现在收纳里）：总开关、输入栏按钮排位、大导航按钮；关闭总开关后设置页仍可打开
> - 仿玻璃尊重系统「降低透明度」辅助功能；玻璃外观更新加缓存，减少重复布局计算
> - 底栏图标识别改用 UIImageView 类判断，不再靠类名子串
> - 构建：GitHub Actions 自动构建未混淆的 rootless 包；Makefile 的 sed 改为跨平台写法
>
> 多开（克隆微信）暂不支持：过滤仍为正版微信 Bundle ID。

WCDuoStyle 是适用于 iOS 微信的越狱插件。iOS 26 及以上使用系统原生液态玻璃，较早的系统使用仿液态样式。插件还调整了搜索、导航、底栏和安全区的显示。当前版本以微信 8.0.81 为开发基线。

## 安装

从 [Releases](https://github.com/5hux1n/WCDuoStyle/releases) 下载与你的越狱环境对应的 `.deb`，用包管理器安装后重启微信。已有相同插件时直接升级对应的包。

| 环境 | 安装包后缀 |
| --- | --- |
| RootHide | `_roothide.deb` |
| Rootless | `_rootless.deb` |
| Rootful | `_rootful.deb` |

## 构建

需要 macOS、Xcode 和 Theos。RootHide 使用支持 RootHide 的 Theos。默认查找 `~/theos` 和 `~/theos-roothide`，可用 `WCD_THEOS` 和 `WCD_THEOS_ROOTHIDE` 指定安装路径。

```sh
WCD_OBFUSCATE=0 ./scripts/build-local.sh rootless
```

可传入 `roothide`、`rootless` 或 `rootful`，也可省略参数以构建三种包。产物输出到 `dist/<版本>/`。混淆构建需要兼容的 LLVM 和 Hikari 插件，可通过 `WCD_HIKARI_CLANG` 和 `WCD_HIKARI_PLUGIN` 指定路径。

## 许可证

[MIT](LICENSE)
