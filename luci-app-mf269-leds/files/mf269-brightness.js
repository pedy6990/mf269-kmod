'use strict';
'require baseclass';
'require form';

/* Not a real trigger: kernel=true keeps it out of the Trigger list,
 * but LuCI still calls addFormOptions() for the edit dialog. */
return baseclass.extend({
	trigger: 'MF269 brightness',
	kernel: true,
	addFormOptions: function(s) {
		var o = s.option(form.Value, 'mf269_brightness', _('Brightness'), '0 - 255');
		o.datatype = 'range(0,255)';
		o.modalonly = true;
		o.rmempty = true;
		[ 'blue:wifi', 'orange:wifi', 'blue:network', 'orange:network' ].forEach(function(n) {
			o.depends('sysfs', 'mf269:' + n);
		});

		var night = s.option(form.ListValue, 'mf269_night', _('Night mode'), _('Active from 22:00 to 06:00'));
		night.value('disable', _('Disable'));
		night.value('dim', _('Dim (30%)'));
		night.value('off', _('Off'));
		night.default = 'disable';
		night.modalonly = true;
		[ 'blue:wifi', 'orange:wifi', 'blue:network', 'orange:network' ].forEach(function(n) {
			night.depends('sysfs', 'mf269:' + n);
		});
	}
});
