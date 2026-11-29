module.exports = {
  name: "font-slider",
  template: [
    '<div class="component component-font-slider">',
    '  <div class="ends"><span>Digital</span><span>Organic</span></div>',
    '  <input data-manipulator-target type="range" min="0" max="4" step="1" value="2" />',
    "</div>"
  ].join(""),
  style: [
    ".component-font-slider .ends {",
    "  display: flex;",
    "  justify-content: space-between;",
    "  color: #a4a4a4;",
    "  font-size: 0.85em;",
    "  margin-bottom: 0.35rem;",
    "}",
    ".component-font-slider input[type=range] {",
    "  width: 100%;",
    "  margin: 0;",
    "}"
  ].join("\n"),
  manipulator: "slider",
  defaults: {
    defaultValue: 2
  }
};
