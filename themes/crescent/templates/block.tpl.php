<?php

/**
 * @file
 * Default theme implementation to display a block.
 *
 * Available variables:
 * - $block->subject: Block title.
 * - $content: Block content.
 * - $block->module: Module that generated the block.
 * - $block->delta: An ID for the block, unique within each module.
 * - $block->region: The block region embedding the current block.
 * - $classes: String of classes that can be used to style contextually through
 *   CSS. It can be manipulated through the variable $classes_array from
 *   preprocess functions. The default values can be one or more of the
 *   following:
 *   - block: The current template type, i.e., "theming hook".
 *   - block-[module]: The module generating the block. For example, the user
 *     module is responsible for handling the default user navigation block. In
 *     that case the class would be 'block-user'.
 * - $title_prefix (array): An array containing additional output populated by
 *   modules, intended to be displayed in front of the main title tag that
 *   appears in the template.
 * - $title_suffix (array): An array containing additional output populated by
 *   modules, intended to be displayed after the main title tag that appears in
 *   the template.
 *
 * Helper variables:
 * - $classes_array: Array of html class attribute values. It is flattened
 *   into a string within the variable $classes.
 * - $block_zebra: Outputs 'odd' and 'even' dependent on each block region.
 * - $zebra: Same output as $block_zebra but independent of any block region.
 * - $block_id: Counter dependent on each block region.
 * - $id: Same output as $block_id but independent of any block region.
 * - $is_front: Flags true when presented in the front page.
 * - $logged_in: Flags true when the current user is a logged-in member.
 * - $is_admin: Flags true when the current user is an administrator.
 * - $block_html_id: A valid HTML ID and guaranteed unique.
 *
 * @see template_preprocess()
 * @see template_preprocess_block()
 * @see template_process()
 *
 * @ingroup themeable
 */
?>

<!--	Block TPL #<?php print $block_html_id; ?> -->
<?php if ($oa_doubler->type == 'out') { ?>
<?php echo $oa_doubler->open; ?>
<?php } ?> 
<<?php echo $oa_tag; ?> id="<?php echo $oa_fine_id; ?>" class="<?php print $classes; ?>"<?php print $attributes; ?>>
<?php if ($oa_doubler->type == 'in') { ?>
<?php echo $oa_doubler->open; ?>
<?php } ?> 
<?php print render($title_prefix); ?>
<?php if ($block->subject): ?>
<<?php echo $oa_hh; ?><?php print $title_attributes; ?>><?php print $block->subject ?></<?php echo $oa_hh; ?>>
<?php endif;?>
<?php print render($title_suffix); ?>
<?php print $content ?>
<?php if ($oa_doubler->type == 'in') { ?>
<?php echo $oa_doubler->close; ?>
<?php } ?> 
</<?php echo $oa_tag; ?>><!--//#<?php echo $oa_fine_id; ?>-->
<!--	// Block TPL #<?php print $block_html_id; ?> -->
<?php if ($oa_doubler->type == 'out') { ?>
<?php echo $oa_doubler->close; ?>
<?php } ?> 

<?php
/*
<?php if ($oa_fine_id == 'gnc'): ?>
<pre>elements: <?php print_r($elements); ?></pre>
<?php endif; ?>
*/
?>