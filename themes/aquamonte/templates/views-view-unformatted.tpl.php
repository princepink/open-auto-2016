<?php

/**
 * @file
 * Default simple view template to display a list of rows.
 *
 * @ingroup views_templates
 */
?>

<!--	Views View Unformatted TPL -->
<?php if (!empty($title)): ?>
<h3><?php print $title; ?></h3>
<?php endif; ?>
<?php 
$am_class_format = ' class="%s"';
$am_class = null;
if (!empty($am_fields_classes)) {
	$am_class = sprintf($am_class_format, implode(' ', $am_fields_classes));
}
foreach ($rows as $id => $row) {
	if ($am_fields_wrap) {
		echo "<$am_fields_tag$am_class>";
	}
	echo $row;
	if ($am_fields_wrap) {
		echo "</$am_fields_tag>\n";
	}
}
?>
<!--	// Views View Unformatted TPL -->
