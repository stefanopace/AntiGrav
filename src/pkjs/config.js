const flick_count_options = [
  { "label": "Single flick", "value": "1" },
  { "label": "Double flick", "value": "2" },
  { "label": "Triple flick", "value": "3" },
  { "label": "Quadruple flick", "value": "4" }
];

const hide_flick_count_options = [
  { "label": "Off", "value": "0" },
  { "label": "Single flick", "value": "1" },
  { "label": "Double flick", "value": "2" },
  { "label": "Triple flick", "value": "3" },
  { "label": "Quadruple flick", "value": "4" }
];

function groupedSection(group, items) {
  for (var i = 0; i < items.length; i++) {
    items[i].group = group;
  }
  return {
    type: "section",
    items: items
  };
}

module.exports = [
  {
    "type": "heading",
    "defaultValue": "Aux",
    "size": "1"
  },

  {
    "type": "submit",
    "defaultValue": "Save Settings"
  },

  {
    "type": "tabs",
    "id": "settings-tabs",
    "defaultValue": "style",
    "options": [
      { "label": "Style", "value": "style" },
      { "label": "Date & Time", "value": "time-date" },
      { "label": "Complications", "value": "complications" },
      { "label": "Behaviors", "value": "behaviours" },
      { "label": "Colors", "value": "colors" }
    ]
  },

  groupedSection("style", [
    {
      "type": "heading",
      "defaultValue": "Wrist",
      "size": "3"
    },
    {
      "type": "toggle",
      "messageKey": "RightWrist",
      "label": "Right wrist",
      "description": "ⓘ Uses the mirrored layout.",
      "defaultValue": false
    },
    {
      "type": "heading",
      "defaultValue": "Font",
      "size": "3"
    },
    {
      "type": "font-slider",
      "messageKey": "Font",
      "defaultValue": 2
    },
    {
      "type": "heading",
      "defaultValue": "Colors",
      "size": "3"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorAccent",
      "label": "Accent color",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorAccentEnd",
      "label": "Accent end",
      "description": "ⓘ The column fades from Accent color to this color.",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "toggle",
      "messageKey": "InvertColors",
      "label": "Invert colors",
      "defaultValue": false
    }
  ]),
  groupedSection("time-date", [
    {
      "type": "heading",
      "defaultValue": "Date",
      "size": "3"
    },
    {
      "type": "select",
      "messageKey": "Language",
      "label": "Language",
      "defaultValue": "EN",
      "options": [
        { "label": "English", "value": "EN" },
        { "label": "Español", "value": "ES" },
        { "label": "Français", "value": "FR" },
        { "label": "Português", "value": "PT" },
        { "label": "Deutsch", "value": "DE" },
        { "label": "Italiano", "value": "IT" },
        { "label": "Nederlands", "value": "NL" },
        { "label": "Svenska", "value": "SV" },
        { "label": "Dansk", "value": "DA" },
        { "label": "Norsk bokmål", "value": "NB" },
        { "label": "Bahasa Indonesia", "value": "ID" },
        { "label": "Tagalog", "value": "TL" }
      ]
    },
    {
      "type": "heading",
      "defaultValue": "Leading zeros",
      "size": "4"
    },
    {
      "type": "toggle",
      "messageKey": "MonthLeadingZero",
      "label": "Month",
      "defaultValue": true
    },
    {
      "type": "toggle",
      "messageKey": "DayLeadingZero",
      "label": "Day",
      "defaultValue": true
    }
  ]),
  groupedSection("time-date", [
    {
      "type": "heading",
      "defaultValue": "Time",
      "size": "3"
    },
    {
      "type": "select",
      "messageKey": "PinPopupLarge",
      "label": "Keep large during a pin",
      "defaultValue": "Minutes",
      "options": [
        { "label": "Minutes", "value": "Minutes" },
        { "label": "Hours", "value": "Hours" }
      ]
    },
    {
      "type": "heading",
      "defaultValue": "Leading zeros",
      "size": "4"
    },
    {
      "type": "toggle",
      "messageKey": "HoursLeadingZero",
      "label": "Hours",
      "defaultValue": true
    },
    {
      "type": "toggle",
      "messageKey": "MinutesLeadingZero",
      "label": "Minutes",
      "defaultValue": true
    },
    {
      "type": "toggle",
      "messageKey": "SecondsLeadingZero",
      "label": "Seconds",
      "defaultValue": true
    }
  ]),

  groupedSection("complications", [
    {
      "type": "heading",
      "defaultValue": "Left bar",
      "size": "3"
    },
    {
      "type": "select",
      "messageKey": "LeftBarSource",
      "label": "Source",
      "defaultValue": "WatchBattery",
      "options": [
        { "label": "Watch battery", "value": "WatchBattery" },
        { "label": "Phone battery", "value": "PhoneBattery" },
        { "label": "Step goal", "value": "StepGoal" },
        { "label": "Seconds", "value": "Seconds" }
      ]
    },
    {
      "type": "heading",
      "defaultValue": "Right bar",
      "size": "3"
    },
    {
      "type": "select",
      "messageKey": "RightBarSource",
      "label": "Source",
      "defaultValue": "WatchBattery",
      "options": [
        { "label": "Watch battery", "value": "WatchBattery" },
        { "label": "Phone battery", "value": "PhoneBattery" },
        { "label": "Step goal", "value": "StepGoal" },
        { "label": "Seconds", "value": "Seconds" }
      ]
    },
    {
      "type": "heading",
      "defaultValue": "Status box",
      "size": "3"
    },
    {
      "type": "select",
      "messageKey": "StatusBoxSource",
      "label": "Source",
      "defaultValue": "WatchBattery",
      "options": [
        { "label": "Watch battery", "value": "WatchBattery" },
        { "label": "Phone battery", "value": "PhoneBattery" },
        { "label": "Step goal", "value": "StepGoal" },
        { "label": "Seconds", "value": "Seconds" }
      ]
    },
    {
      "type": "toggle",
      "messageKey": "StatusBoxBluetoothIcon",
      "label": "Bluetooth disconnected icon",
      "defaultValue": true
    },
    {
      "type": "toggle",
      "messageKey": "StatusBoxQuietTimeIcon",
      "label": "Quiet time icon",
      "defaultValue": true
    }
  ]),

  groupedSection("behaviours", [
    {
      "type": "heading",
      "defaultValue": "Seconds",
      "size": "3"
    },
    {
      "type": "select",
      "messageKey": "ShowSecondsOnTapCount",
      "label": "Reveal on:",
      "defaultValue": "1",
      "options": flick_count_options
    },
    {
      "type": "select",
      "messageKey": "HideSecondsOnTapCount",
      "label": "Hide on:",
      "defaultValue": "0",
      "options": hide_flick_count_options
    },
    {
      "type": "select",
      "messageKey": "ShowOnTapDuration",
      "label": "Reveal duration",
      "defaultValue": "10",
      "options": [
        { "label": "Infinite", "value": "Infinite" },
        { "label": "5 seconds", "value": "5" },
        { "label": "10 seconds", "value": "10" },
        { "label": "30 seconds", "value": "30" },
        { "label": "1 minute", "value": "60" },
        { "label": "2 minutes", "value": "120" }
      ]
    },
    {
      "type": "toggle",
      "messageKey": "SecondsStartActive",
      "label": "Starts revealed",
      "defaultValue": false
    },
    {
      "type": "toggle",
      "messageKey": "HideSecondsOnLowBattery",
      "label": "Disable seconds on low battery",
      "description": "ⓘ Also prevents flick activation",
      "defaultValue": false
    },
    {
      "type": "toggle",
      "messageKey": "HideSecondsOnQuietTime",
      "label": "Disable seconds during Quiet Time",
      "description": "ⓘ Also prevents flick activation",
      "defaultValue": false
    }
  ]),
  groupedSection("behaviours", [
    {
      "type": "heading",
      "defaultValue": "Battery",
      "size": "3"
    },
    {
      "type": "heading",
      "defaultValue": "Watch",
      "size": "4"
    },
    {
      "type": "slider",
      "messageKey": "LowBatteryThreshold",
      "defaultValue": 20,
      "label": "Low battery threshold (%)",
      "min": 0,
      "max": 100,
      "step": 5
    },
    {
      "type": "heading",
      "defaultValue": "Phone",
      "size": "4"
    },
    {
      "type": "slider",
      "messageKey": "PhoneLowBatteryThreshold",
      "defaultValue": 30,
      "label": "Low battery threshold (%)",
      "min": 0,
      "max": 100,
      "step": 5
    }
  ]),
  groupedSection("behaviours", [
    {
      "type": "heading",
      "defaultValue": "Steps",
      "size": "3"
    },
    {
      "type": "slider",
      "messageKey": "StepGoal",
      "defaultValue": 10000,
      "label": "Daily goal",
      "min": 0,
      "max": 30000,
      "step": 1000
    }
  ]),

  groupedSection("colors", [
    {
      "type": "heading",
      "defaultValue": "Custom colors",
      "size": "3"
    },
    {
      "type": "toggle",
      "messageKey": "AdvancedColors",
      "label": "Enable",
      "description": "ⓘ The colors below will override the colors defined in the Style tab",
      "defaultValue": false
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorBackground",
      "label": "Background",
      "defaultValue": "000000"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorHours",
      "label": "Hours",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorMinutes",
      "label": "Minutes",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorDayName",
      "label": "Weekday",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorMonth",
      "label": "Month",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorDayDigits",
      "label": "Day",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorLeftBar",
      "label": "Left bar",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorRightBar",
      "label": "Right bar",
      "defaultValue": "FFFFFF"
    },
    {
      "type": "color",
      "sunlight": false,
      "messageKey": "ColorStatusBox",
      "label": "Status box",
      "defaultValue": "FFFFFF"
    }
  ]),

  {
    "type": "submit",
    "defaultValue": "Save Settings"
  }
];
