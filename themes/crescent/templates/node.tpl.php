<?php
$sys_path = current_path();
$sys_args = explode('/', $sys_path);
$oa_header_elements = array();
$oa_footer_elements = array();

$oa_hides = array(
	'body',
	'comments',
	'links',
	'language',
	'field_visage',
	'field_important',
);

$oa_visage = null;
$oa_primal = $oax->node_primal($type);
$oa_is_important = isset($node->field_important[LANGUAGE_NONE][0]['value']) ? $node->field_important[LANGUAGE_NONE][0]['value'] : false;

if ($oa_primal) {
	$oa_header_elements[] = render($content[$oa_primal]);
	$oa_hides[] = $oa_primal;
}

$oa_hh = 'h2';
if (isset($view) && $view->current_display == 'block') {
	$oa_hh = 'h3';
}

if ($oa_is_important) {
	$title = '<span class="important">' . t('Important') . '</span> ' . $title;
}

switch ($view_mode) {
	case 'teaser':
		array_unshift($oa_header_elements, render($content['field_visage']));
		if ($sys_args[0] == 'taxonomy' && !in_array($type, $oax->noarcs())) {
			array_unshift($oa_header_elements, '<div class="node-type">' . $oax->shuttle_nta($type) . '</div>');
		}
		if ($oax->is_flow($type)) {
			array_unshift($oa_header_elements, $oax->node_publisher($created));
		}
		$oa_title_format = "<$oa_hh><a href=\"$node_url\">%s</a></$oa_hh>";
		$oa_header_elements[] = sprintf($oa_title_format, $title);
		break;
	case 'full':
#dsm($node);
		$oa_visage = render($content['field_visage']);
		$oa_title_format = "<h1>%s</h1>";
		$oa_header_elements[] = sprintf($oa_title_format, $title);
		if ($oax->is_flow($type)) {
			$oa_header_elements[] = $oax->node_publisher($created, false, true);
			$oa_header_elements[] = $oax->node_publisher($node->changed, true, true);
		} else {
			$oa_footer_elements[] = $oax->node_publisher($created);
			$oa_footer_elements[] = $oax->node_publisher($node->changed, true);
		}
		break;
}

foreach ($oa_hides as $oa_hide) {
	hide($content[$oa_hide]);
}
$oa_footer_elements[] = render($content);		// the rests
?>

<!--	Node TPL -->
<article id="node-<?php print $node->nid; ?>" class="<?php print $classes; ?>"<?php print $attributes; ?>>
<?php
$oax->node_builder('header', $view_mode, $oa_header_elements);
echo $oa_visage;
echo render($content['body']); 
$oax->node_builder('footer', $view_mode, $oa_footer_elements); 
?>
</article>
<!--	// Node TPL -->

<?php

/**
 * @file
 * Default theme implementation to display a node.
 *
 * Available variables:
 * - $title: the (sanitized) title of the node.
 * - $content: An array of node items. Use render($content) to print them all,
 *   or print a subset such as render($content['field_example']). Use
 *   hide($content['field_example']) to temporarily suppress the printing of a
 *   given element.
 * - $user_picture: The node author's picture from user-picture.tpl.php.
 * - $date: Formatted creation date. Preprocess functions can reformat it by
 *   calling format_date() with the desired parameters on the $created variable.
 * - $name: Themed username of node author output from theme_username().
 * - $node_url: Direct URL of the current node.
 * - $display_submitted: Whether submission information should be displayed.
 * - $submitted: Submission information created from $name and $date during
 *   template_preprocess_node().
 * - $classes: String of classes that can be used to style contextually through
 *   CSS. It can be manipulated through the variable $classes_array from
 *   preprocess functions. The default values can be one or more of the
 *   following:
 *   - node: The current template type; for example, "theming hook".
 *   - node-[type]: The current node type. For example, if the node is a
 *     "Blog entry" it would result in "node-blog". Note that the machine
 *     name will often be in a short form of the human readable label.
 *   - node-teaser: Nodes in teaser form.
 *   - node-preview: Nodes in preview mode.
 *   The following are controlled through the node publishing options.
 *   - node-promoted: Nodes promoted to the front page.
 *   - node-sticky: Nodes ordered above other non-sticky nodes in teaser
 *     listings.
 *   - node-unpublished: Unpublished nodes visible only to administrators.
 * - $title_prefix (array): An array containing additional output populated by
 *   modules, intended to be displayed in front of the main title tag that
 *   appears in the template.
 * - $title_suffix (array): An array containing additional output populated by
 *   modules, intended to be displayed after the main title tag that appears in
 *   the template.
 *
 * Other variables:
 * - $node: Full node object. Contains data that may not be safe.
 * - $type: Node type; for example, story, page, blog, etc.
 * - $comment_count: Number of comments attached to the node.
 * - $uid: User ID of the node author.
 * - $created: Time the node was published formatted in Unix timestamp.
 * - $classes_array: Array of html class attribute values. It is flattened
 *   into a string within the variable $classes.
 * - $zebra: Outputs either "even" or "odd". Useful for zebra striping in
 *   teaser listings.
 * - $id: Position of the node. Increments each time it's output.
 *
 * Node status variables:
 * - $view_mode: View mode; for example, "full", "teaser".
 * - $teaser: Flag for the teaser state (shortcut for $view_mode == 'teaser').
 * - $page: Flag for the full page state.
 * - $promote: Flag for front page promotion state.
 * - $sticky: Flags for sticky post setting.
 * - $status: Flag for published status.
 * - $comment: State of comment settings for the node.
 * - $readmore: Flags true if the teaser content of the node cannot hold the
 *   main body content.
 * - $is_front: Flags true when presented in the front page.
 * - $logged_in: Flags true when the current user is a logged-in member.
 * - $is_admin: Flags true when the current user is an administrator.
 *
 * Field variables: for each field instance attached to the node a corresponding
 * variable is defined; for example, $node->body becomes $body. When needing to
 * access a field's raw values, developers/themers are strongly encouraged to
 * use these variables. Otherwise they will have to explicitly specify the
 * desired field language; for example, $node->body['en'], thus overriding any
 * language negotiation rule that was previously applied.
 *
 * @see template_preprocess()
 * @see template_preprocess_node()
 * @see template_process()
 *
 * @ingroup themeable
 */
?>