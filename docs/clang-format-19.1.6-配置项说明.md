# clang-format 19.1.6 配置项说明（完整速查）

本文档基于本机工具输出生成：starm-clang-format.exe 19.1.6。

适用范围：.clang-format 文件（主要面向 C/C++，并覆盖 ObjC、JavaScript、Verilog、TableGen 等语言专用项）。

说明约定：

- 类型：bool / int / string / list / enum。
- 可选值：给出常见或标准取值；个别非常冷门项标注为版本相关。
- 当前值：如需查看你仓库当前生效值，执行 starm-clang-format.exe -style=file --dump-config。

## 1. 基础与全局

- Language
  - 作用：指定语言块。
  - 类型：enum。
  - 常见值：Cpp, C, ObjC, JavaScript, Proto, TextProto, TableGen, Verilog。

- BasedOnStyle
  - 作用：继承预置风格作为起点。
  - 类型：enum。
  - 常见值：LLVM, Google, Chromium, Mozilla, WebKit, Microsoft, GNU。

- Standard
  - 作用：C++ 标准推断。
  - 类型：enum。
  - 常见值：Auto, Latest, Cpp03, Cpp11, Cpp14, Cpp17, Cpp20。

- DisableFormat
  - 作用：关闭格式化。
  - 类型：bool。

- ColumnLimit
  - 作用：列宽上限。
  - 类型：int。
  - 常见值：80, 100, 120, 0（禁用列宽限制）。

- LineEnding
  - 作用：行尾风格。
  - 类型：enum。
  - 常见值：LF, CRLF, DeriveLF, DeriveCRLF。

- InsertNewlineAtEOF
  - 作用：文件末尾补换行。
  - 类型：bool。

## 2. 缩进

- IndentWidth：基本缩进宽度，int。
- TabWidth：Tab 显示宽度，int。
- UseTab：Tab 使用策略，enum，常见值 Never, ForIndentation, ForContinuationAndIndentation, Always。
- ContinuationIndentWidth：续行缩进宽度，int。
- ConstructorInitializerIndentWidth：构造初始化列表缩进，int。
- ObjCBlockIndentWidth：ObjC block 缩进，int。
- PPIndentWidth：预处理缩进宽度，int（-1 表示跟随 IndentWidth）。
- NamespaceIndentation：命名空间缩进，enum，None, Inner, All。
- IndentCaseLabels：case 标签缩进，bool。
- IndentCaseBlocks：case 下代码块缩进，bool。
- IndentAccessModifiers：访问修饰符缩进，bool。
- AccessModifierOffset：访问修饰符偏移量，int。
- IndentGotoLabels：goto 标签缩进，bool。
- IndentPPDirectives：预处理缩进策略，enum，None, AfterHash, BeforeHash, Leave。
- IndentExternBlock：extern 块缩进策略，enum，NoIndent, AfterExternBlock, Indent。
- IndentWrappedFunctionNames：换行函数名缩进，bool。
- IndentRequiresClause：requires 子句缩进，bool。

## 3. 对齐

- AlignAfterOpenBracket：开括号后对齐，enum，Align, DontAlign, AlwaysBreak, BlockIndent。
- AlignOperands：二元操作符对齐，enum，Align, DontAlign, AlignAfterOperator。
- AlignEscapedNewlines：反斜杠续行对齐，enum，DontAlign, Left, LeftWithLastLine, Right。
- AlignArrayOfStructures：结构体数组列对齐，enum，None, Left, Right。
- AlignTrailingComments.Kind：尾注释对齐策略，enum，Always, Never, Leave。
- AlignTrailingComments.OverEmptyLines：跨空行对齐，int。

连续对齐族（以下结构一致）：

- AlignConsecutiveAssignments
- AlignConsecutiveBitFields
- AlignConsecutiveDeclarations
- AlignConsecutiveMacros
- AlignConsecutiveShortCaseStatements
- AlignConsecutiveTableGenBreakingDAGArgColons
- AlignConsecutiveTableGenCondOperatorColons
- AlignConsecutiveTableGenDefinitionColons

连续对齐子项：

- Enabled：是否启用，bool。
- AcrossEmptyLines：是否跨空行，bool。
- AcrossComments：是否跨注释，bool。
- AlignCompound：是否对齐复合赋值，bool。
- AlignFunctionPointers：是否对齐函数指针，bool。
- PadOperators：是否填充操作符宽度，bool。
- AlignCaseArrows：仅 short case 语句，是否对齐箭头，bool。
- AlignCaseColons：仅 short case 语句，是否对齐冒号，bool。

## 4. 大括号与块

- BreakBeforeBraces：大括号总策略，enum，Attach, Linux, Mozilla, Stroustrup, Allman, Whitesmiths, GNU, WebKit, Custom。
- BraceWrapping：仅 BreakBeforeBraces=Custom 时生效的细粒度子项。
  - AfterCaseLabel, AfterClass, AfterControlStatement, AfterEnum, AfterExternBlock, AfterFunction, AfterNamespace, AfterObjCDeclaration, AfterStruct, AfterUnion：bool 或 enum（控制语句通常为 Never/MultiLine/Always）。
  - BeforeCatch, BeforeElse, BeforeLambdaBody, BeforeWhile：bool。
  - IndentBraces：大括号是否额外缩进，bool。
  - SplitEmptyFunction, SplitEmptyRecord, SplitEmptyNamespace：空体是否拆分，bool。
- InsertBraces：自动为控制语句补花括号，bool。
- RemoveBracesLLVM：按 LLVM 规则移除可省略花括号，bool。
- SpaceInEmptyBlock：空块内部空格，bool。

## 5. 断行

- BreakBeforeBinaryOperators：二元运算符换行位置，enum，None, NonAssignment, All。
- BreakBeforeTernaryOperators：三元运算符前断行，bool。
- BreakBeforeConceptDeclarations：concept 声明断行，enum，Never, Allowed, Always。
- BreakBeforeInlineASMColon：内联 asm 冒号断行，enum，Never, OnlyMultiline, Always。
- BreakAfterReturnType：返回类型断行，enum，None, Automatic, ExceptShortType, All, TopLevel。
- AlwaysBreakAfterDefinitionReturnType：定义返回类型断行（旧兼容项），enum，None, All, TopLevel。
- BreakTemplateDeclarations：模板声明断行，enum，No, MultiLine, Yes。
- BreakConstructorInitializers：构造初始化列表断行，enum，BeforeColon, BeforeComma, AfterColon。
- BreakInheritanceList：继承列表断行，enum，BeforeColon, BeforeComma, AfterColon, AfterComma。
- BreakFunctionDefinitionParameters：函数定义参数是否断到下一行，bool。
- BreakStringLiterals：字符串是否可断行，bool。
- BreakAdjacentStringLiterals：相邻字符串字面量是否断开，bool。
- BreakAfterAttributes：属性后断行策略，enum，Never, Leave, Always。
- BreakAfterJavaFieldAnnotations：Java 字段注解后断行，bool。
- BreakArrays：数组初始化断行策略，bool。
- AlwaysBreakBeforeMultilineStrings：多行字符串前总断行，bool。

## 6. 短语句压缩

- AllowAllArgumentsOnNextLine：参数可整体移到下一行，bool。
- AllowAllParametersOfDeclarationOnNextLine：声明参数可整体下移，bool。
- AllowShortBlocksOnASingleLine：短代码块单行，enum，Never, Empty, Always。
- AllowShortFunctionsOnASingleLine：短函数单行，enum，None, InlineOnly, Empty, Inline, All。
- AllowShortIfStatementsOnASingleLine：短 if 单行，enum，Never, WithoutElse, OnlyFirstIf, AllIfsAndElse。
- AllowShortLoopsOnASingleLine：短循环单行，bool。
- AllowShortLambdasOnASingleLine：短 lambda 单行，enum，None, Empty, Inline, All。
- AllowShortEnumsOnASingleLine：短 enum 单行，bool。
- AllowShortCaseLabelsOnASingleLine：短 case label 单行，bool。
- AllowShortCaseExpressionOnASingleLine：短 case expression 单行，bool。
- AllowShortCompoundRequirementOnASingleLine：短 requires 复合要求单行，bool。
- AllowBreakBeforeNoexceptSpecifier：noexcept 前换行，enum，Never, OnlyWithParen, Always。

## 7. 参数打包与列表布局

- BinPackArguments：调用参数紧凑打包，bool。
- BinPackParameters：声明参数紧凑打包，enum/bool（版本兼容），常见 BinPack, OnePerLine, AlwaysOnePerLine。
- ExperimentalAutoDetectBinPacking：自动检测打包风格，bool。
- PackConstructorInitializers：构造初始化打包，enum，Never, BinPack, CurrentLine, NextLine, NextLineOnly。
- Cpp11BracedListStyle：C++11 花括号列表风格，bool。
- InsertTrailingCommas：尾逗号策略，enum，None, Wrapped。

## 8. 指针、引用、限定词

- PointerAlignment：指针星号位置，enum，Left, Right, Middle。
- ReferenceAlignment：引用符位置，enum，Pointer, Left, Right, Middle。
- DerivePointerAlignment：从代码自动推断指针对齐，bool。
- QualifierAlignment：限定词对齐，enum，Leave, Left, Right, Custom。
- SpaceAroundPointerQualifiers：限定词周围空格，enum，Default, Before, After, Both。

## 9. 空格

- SpaceBeforeParens：括号前空格策略，enum，Never, ControlStatements, ControlStatementsExceptControlMacros, NonEmptyParentheses, Always, Custom。
- SpaceBeforeParensOptions：当 SpaceBeforeParens=Custom 时细分。
  - AfterControlStatements
  - AfterForeachMacros
  - AfterFunctionDefinitionName
  - AfterFunctionDeclarationName
  - AfterIfMacros
  - AfterOverloadedOperator
  - AfterPlacementOperator
  - AfterRequiresInClause
  - AfterRequiresInExpression
  - BeforeNonEmptyParentheses
  以上均为 bool。

- SpaceBeforeAssignmentOperators：赋值号前空格，bool。
- SpaceBeforeCaseColon：case 冒号前空格，bool。
- SpaceBeforeCtorInitializerColon：构造初始化冒号前空格，bool。
- SpaceBeforeInheritanceColon：继承冒号前空格，bool。
- SpaceBeforeRangeBasedForLoopColon：范围 for 冒号前空格，bool。
- SpaceBeforeSquareBrackets：方括号前空格，bool。
- SpaceBeforeCpp11BracedList：花括号列表前空格，bool。
- SpaceBeforeJsonColon：JSON 冒号前空格，bool。
- SpaceAfterCStyleCast：C 风格强转后空格，bool。
- SpaceAfterLogicalNot：逻辑非后空格，bool。
- SpaceAfterTemplateKeyword：template 后空格，bool。

- SpacesInParens：括号内空格策略，enum，Never, Custom。
- SpacesInParensOptions：Custom 细分，均为 bool。
  - ExceptDoubleParentheses
  - InCStyleCasts
  - InConditionalStatements
  - InEmptyParentheses
  - Other

- SpacesInAngles：模板尖括号内空格，enum，Never, Always, Leave。
- SpacesInSquareBrackets：方括号内空格，bool。
- SpacesInContainerLiterals：容器字面量空格，bool。
- SpacesInLineCommentPrefix.Minimum：行注释前缀最小空格，int。
- SpacesInLineCommentPrefix.Maximum：行注释前缀最大空格，int。
- SpacesBeforeTrailingComments：行尾注释前空格数，int。

## 10. 空行、注释与结构整理

- MaxEmptyLinesToKeep：最多保留连续空行，int。
- KeepEmptyLines.AtStartOfFile：文件开头空行保留，bool。
- KeepEmptyLines.AtStartOfBlock：块开头空行保留，bool。
- KeepEmptyLines.AtEndOfFile：文件结尾空行保留，bool。
- EmptyLineBeforeAccessModifier：访问修饰符前空行，enum，Never, Leave, LogicalBlock, Always。
- EmptyLineAfterAccessModifier：访问修饰符后空行，enum，Never, Leave, Always。
- ReflowComments：重排注释文本，bool。
- CommentPragmas：匹配后不重排注释的正则，string。
- FixNamespaceComments：修复命名空间尾注释，bool。
- CompactNamespaces：压缩嵌套命名空间，bool。
- SeparateDefinitionBlocks：定义块之间空行策略，enum，Leave, Always, Never。
- ShortNamespaceLines：短命名空间行阈值，int。

## 11. include / using 排序

- SortIncludes：是否排序 include，enum/bool，常见 Never, CaseSensitive, CaseInsensitive。
- IncludeBlocks：include 分组策略，enum，Preserve, Merge, Regroup。
- IncludeCategories：按正则分组并排序，list。
  - Regex：匹配规则，string。
  - Priority：分组优先级，int。
  - SortPriority：组内排序优先级，int。
  - CaseSensitive：区分大小写，bool。
- IncludeIsMainRegex：主头文件识别正则，string。
- IncludeIsMainSourceRegex：主源文件识别正则，string。
- MainIncludeChar：主 include 使用引号风格，enum，Quote, AngleBracket, Any。
- SortUsingDeclarations：using 排序，enum，Lexicographic, LexicographicNumeric, Numeric, Never。
- SortJavaStaticImport：Java static import 排序，enum，Before, After。

## 12. 预处理与宏语义

- ForEachMacros：按 foreach 语义处理的宏名列表，list。
- IfMacros：按 if 语义处理的宏名列表，list。
- StatementMacros：按语句宏处理列表，list。
- StatementAttributeLikeMacros：按属性语句宏处理列表，list。
- AttributeMacros：按属性宏处理列表，list。
- WhitespaceSensitiveMacros：空格敏感宏列表，list。
- MacroBlockBegin：宏块起始正则，string。
- MacroBlockEnd：宏块结束正则，string。
- SkipMacroDefinitionBody：是否跳过宏定义体格式化，bool。

## 13. C++ 现代语法

- RequiresClausePosition：requires 子句位置，enum，OwnLine, OwnLineWithBrace, WithPreceding, WithFollowing, SingleLine。
- RequiresExpressionIndentation：requires 表达式缩进，enum，OuterScope, Keyword。
- RemoveParentheses：是否移除多余括号，enum，Leave, MultipleParentheses, ReturnStatement, etc（版本相关）。
- RemoveSemicolon：是否移除多余分号，bool。
- BreakBeforeConceptDeclarations：见断行章节。
- AllowShortCompoundRequirementOnASingleLine：见短语句章节。

## 14. 数字字面量

- IntegerLiteralSeparator.Binary：二进制分隔间隔，int。
- IntegerLiteralSeparator.BinaryMinDigits：二进制最小位数阈值，int。
- IntegerLiteralSeparator.Decimal：十进制分隔间隔，int。
- IntegerLiteralSeparator.DecimalMinDigits：十进制最小位数阈值，int。
- IntegerLiteralSeparator.Hex：十六进制分隔间隔，int。
- IntegerLiteralSeparator.HexMinDigits：十六进制最小位数阈值，int。

## 15. 代价模型（Penalty）

以下均为 int，值越大越不倾向该断行：

- PenaltyBreakAssignment
- PenaltyBreakBeforeFirstCallParameter
- PenaltyBreakComment
- PenaltyBreakFirstLessLess
- PenaltyBreakOpenParenthesis
- PenaltyBreakScopeResolution
- PenaltyBreakString
- PenaltyBreakTemplateDeclaration
- PenaltyExcessCharacter
- PenaltyIndentedWhitespace
- PenaltyReturnTypeOnItsOwnLine

## 16. RawStringFormats

- RawStringFormats：为原始字符串内嵌语言指定子风格，list。
  - Language：目标语言，enum。
  - Delimiters：分隔符列表，list。
  - EnclosingFunctions：包裹函数列表，list。
  - CanonicalDelimiter：规范分隔符，string。
  - BasedOnStyle：该子语言基础风格，string。

## 17. 语言专用项

ObjC：

- ObjCBinPackProtocolList：协议列表打包，enum，Auto, Always, Never。
- ObjCBreakBeforeNestedBlockParam：嵌套 block 参数前断行，bool。
- ObjCSpaceAfterProperty：@property 后空格，bool。
- ObjCSpaceBeforeProtocolList：协议列表前空格，bool。

JavaScript：

- JavaScriptQuotes：引号风格，enum，Leave, Single, Double。
- JavaScriptWrapImports：import 是否换行包装，bool。

Verilog：

- VerilogBreakBetweenInstancePorts：实例端口间换行，bool。

TableGen：

- TableGenBreakInsideDAGArg：DAG 参数内换行，enum，DontBreak, BreakElements, BreakAll。

## 18. 其他常见项

- BitFieldColonSpacing：位域冒号空格，enum，Both, None, Before, After。
- LambdaBodyIndentation：lambda 体缩进基准，enum，Signature, OuterScope。
- IfMacros, ForEachMacros 等见宏语义章节。

## 19. 配置建议（针对当前仓库）

你当前仓库的 .clang-format 已设置：

- Google 基础风格
- 4 空格缩进
- 列宽 100
- Allman 大括号
- 禁止 include 排序

这套组合可读性较强，且对嵌入式 C/C++ 工程兼容性较好。

## 20. 如何验证单个选项

1. 在 .clang-format 中修改某项。
2. 执行：
   starm-clang-format.exe -style=file --dump-config
3. 对样例文件执行：
   starm-clang-format.exe -i 路径/文件.cpp
4. 用 git diff 观察行为是否符合预期。

## 21. 重要提示

- 可选值会随版本变化，尤其是较新的 C++ 规则与冷门语言规则。
- 若某项写错，clang-format 通常会报 unknown key 或 invalid value。
- 团队协作时建议固定版本（本仓库建议固定 19.1.x）。

## 附录 A：键名完整索引（来自 --dump-config，共 211 项）

下面按工具输出顺序列出全部键名（含嵌套子键）。

- Language
- AccessModifierOffset
- AlignAfterOpenBracket
- AlignArrayOfStructures
- AlignConsecutiveAssignments
- Enabled
- AcrossEmptyLines
- AcrossComments
- AlignCompound
- AlignFunctionPointers
- PadOperators
- AlignConsecutiveBitFields
- AlignConsecutiveDeclarations
- AlignConsecutiveMacros
- AlignConsecutiveShortCaseStatements
- AlignCaseArrows
- AlignCaseColons
- AlignConsecutiveTableGenBreakingDAGArgColons
- AlignConsecutiveTableGenCondOperatorColons
- AlignConsecutiveTableGenDefinitionColons
- AlignEscapedNewlines
- AlignOperands
- AlignTrailingComments
- Kind
- OverEmptyLines
- AllowAllArgumentsOnNextLine
- AllowAllParametersOfDeclarationOnNextLine
- AllowBreakBeforeNoexceptSpecifier
- AllowShortBlocksOnASingleLine
- AllowShortCaseExpressionOnASingleLine
- AllowShortCaseLabelsOnASingleLine
- AllowShortCompoundRequirementOnASingleLine
- AllowShortEnumsOnASingleLine
- AllowShortFunctionsOnASingleLine
- AllowShortIfStatementsOnASingleLine
- AllowShortLambdasOnASingleLine
- AllowShortLoopsOnASingleLine
- AlwaysBreakAfterDefinitionReturnType
- AlwaysBreakBeforeMultilineStrings
- AttributeMacros
- BinPackArguments
- BinPackParameters
- BitFieldColonSpacing
- BraceWrapping
- AfterCaseLabel
- AfterClass
- AfterControlStatement
- AfterEnum
- AfterExternBlock
- AfterFunction
- AfterNamespace
- AfterObjCDeclaration
- AfterStruct
- AfterUnion
- BeforeCatch
- BeforeElse
- BeforeLambdaBody
- BeforeWhile
- IndentBraces
- SplitEmptyFunction
- SplitEmptyRecord
- SplitEmptyNamespace
- BreakAdjacentStringLiterals
- BreakAfterAttributes
- BreakAfterJavaFieldAnnotations
- BreakAfterReturnType
- BreakArrays
- BreakBeforeBinaryOperators
- BreakBeforeConceptDeclarations
- BreakBeforeBraces
- BreakBeforeInlineASMColon
- BreakBeforeTernaryOperators
- BreakConstructorInitializers
- BreakFunctionDefinitionParameters
- BreakInheritanceList
- BreakStringLiterals
- BreakTemplateDeclarations
- ColumnLimit
- CommentPragmas
- CompactNamespaces
- ConstructorInitializerIndentWidth
- ContinuationIndentWidth
- Cpp11BracedListStyle
- DerivePointerAlignment
- DisableFormat
- EmptyLineAfterAccessModifier
- EmptyLineBeforeAccessModifier
- ExperimentalAutoDetectBinPacking
- FixNamespaceComments
- ForEachMacros
- IfMacros
- IncludeBlocks
- IncludeCategories
- Priority
- SortPriority
- CaseSensitive
- IncludeIsMainRegex
- IncludeIsMainSourceRegex
- IndentAccessModifiers
- IndentCaseBlocks
- IndentCaseLabels
- IndentExternBlock
- IndentGotoLabels
- IndentPPDirectives
- IndentRequiresClause
- IndentWidth
- IndentWrappedFunctionNames
- InsertBraces
- InsertNewlineAtEOF
- InsertTrailingCommas
- IntegerLiteralSeparator
- Binary
- BinaryMinDigits
- Decimal
- DecimalMinDigits
- Hex
- HexMinDigits
- JavaScriptQuotes
- JavaScriptWrapImports
- KeepEmptyLines
- AtEndOfFile
- AtStartOfBlock
- AtStartOfFile
- LambdaBodyIndentation
- LineEnding
- MacroBlockBegin
- MacroBlockEnd
- MainIncludeChar
- MaxEmptyLinesToKeep
- NamespaceIndentation
- ObjCBinPackProtocolList
- ObjCBlockIndentWidth
- ObjCBreakBeforeNestedBlockParam
- ObjCSpaceAfterProperty
- ObjCSpaceBeforeProtocolList
- PackConstructorInitializers
- PenaltyBreakAssignment
- PenaltyBreakBeforeFirstCallParameter
- PenaltyBreakComment
- PenaltyBreakFirstLessLess
- PenaltyBreakOpenParenthesis
- PenaltyBreakScopeResolution
- PenaltyBreakString
- PenaltyBreakTemplateDeclaration
- PenaltyExcessCharacter
- PenaltyIndentedWhitespace
- PenaltyReturnTypeOnItsOwnLine
- PointerAlignment
- PPIndentWidth
- QualifierAlignment
- RawStringFormats:
- ReferenceAlignment
- ReflowComments
- RemoveBracesLLVM
- RemoveParentheses
- RemoveSemicolon
- RequiresClausePosition
- RequiresExpressionIndentation
- SeparateDefinitionBlocks
- ShortNamespaceLines
- SkipMacroDefinitionBody
- SortIncludes
- SortJavaStaticImport
- SortUsingDeclarations
- SpaceAfterCStyleCast
- SpaceAfterLogicalNot
- SpaceAfterTemplateKeyword
- SpaceAroundPointerQualifiers
- SpaceBeforeAssignmentOperators
- SpaceBeforeCaseColon
- SpaceBeforeCpp11BracedList
- SpaceBeforeCtorInitializerColon
- SpaceBeforeInheritanceColon
- SpaceBeforeJsonColon
- SpaceBeforeParens
- SpaceBeforeParensOptions
- AfterControlStatements
- AfterForeachMacros
- AfterFunctionDefinitionName
- AfterFunctionDeclarationName
- AfterIfMacros
- AfterOverloadedOperator
- AfterPlacementOperator
- AfterRequiresInClause
- AfterRequiresInExpression
- BeforeNonEmptyParentheses
- SpaceBeforeRangeBasedForLoopColon
- SpaceBeforeSquareBrackets
- SpaceInEmptyBlock
- SpacesBeforeTrailingComments
- SpacesInAngles
- SpacesInContainerLiterals
- SpacesInLineCommentPrefix
- Minimum
- Maximum
- SpacesInParens
- SpacesInParensOptions
- ExceptDoubleParentheses
- InCStyleCasts
- InConditionalStatements
- InEmptyParentheses
- Other
- SpacesInSquareBrackets
- Standard
- StatementAttributeLikeMacros
- StatementMacros
- TableGenBreakInsideDAGArg
- TabWidth
- UseTab
- VerilogBreakBetweenInstancePorts
- WhitespaceSensitiveMacros
